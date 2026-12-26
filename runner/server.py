"""Compiles and runs submitted C++ code. Standard library only.

Listens on a Unix socket. One request looks like:
    POST /run  {"files": {"solution.cpp": "..."}, "main": "solution.cpp", "inputs": ["1 2\n"]}
and the answer is:
    {"compile": {"ok": true, "stderr": "", "ms": 900},
     "runs": [{"status": "ok", "stdout": "3\n", "stderr": "", "ms": 12}]}

Every job borrows a "slot": its own user id, so jobs cannot touch each other or
this server, and everything a job started can be killed by user id.
"""
import json
import os
import queue
import shutil
import signal
import socketserver
import subprocess
import tempfile
import time
from http.server import BaseHTTPRequestHandler

SOCKET = "/run/heapbound/runner.sock"
WORK = "/work"
FLAGS = ["-std=c++20", "-Wall", "-Wextra", "-fsanitize=address,undefined"]
# Extra flags that only improve crash reports.
DEBUG_FLAGS = ["-g1", "-fno-omit-frame-pointer", "-fno-sanitize-recover=undefined",
               "-fdiagnostics-color=never"]

COMPILE_SECONDS = 10
RUN_SECONDS = 2
MEMORY_MB = 256
OUTPUT_BYTES = 64 * 1024
MAX_REQUEST = 2 * 1024 * 1024
MAX_INPUTS = 50

SLOTS = queue.Queue()
for number in range(int(os.environ.get("SLOTS", "4"))):
    SLOTS.put(2000 + number)

SANITIZER_ENV = {
    "PATH": "/usr/local/bin:/usr/bin:/bin",
    "LD_LIBRARY_PATH": "/usr/local/lib64",
    "LANG": "C.UTF-8",
    "ASAN_OPTIONS": f"hard_rss_limit_mb={MEMORY_MB}:max_allocation_size_mb={MEMORY_MB}"
                    ":handle_abort=1:color=never",  # handle_abort: show where a failed check happened
    "UBSAN_OPTIONS": "print_stacktrace=0:color=never",
}


def limited(command, cpu_seconds, file_bytes, processes):
    """Prefix a command with kernel limits. choom makes it the first OOM victim."""
    return ["choom", "-n", "1000", "--", "prlimit", f"--cpu={cpu_seconds}",
            f"--fsize={file_bytes}", f"--nproc={processes}", "--core=0",
            "--nofile=64", "--"] + command


def processes_of(uid):
    """Process ids owned by this slot, including zombies not yet collected."""
    found = []
    for pid in filter(str.isdigit, os.listdir("/proc")):
        try:
            if os.stat(f"/proc/{pid}").st_uid == uid:
                found.append(int(pid))
        except (FileNotFoundError, ProcessLookupError):
            pass
    return found


def kill_everything(uid):
    """Kill every process owned by this slot, even ones that tried to hide.

    `kill -1` run as the slot user hits all its processes in one kernel call, so
    a fork bomb cannot outrun it. Then wait until they are really gone: leftovers
    would count against the process limit of the next job in this slot."""
    for _ in range(200):
        if not processes_of(uid):
            return
        subprocess.run(["/bin/sh", "-c", "kill -9 -1"], user=uid, group=uid, extra_groups=[],
                       stderr=subprocess.DEVNULL)
        time.sleep(0.01)
    raise OSError("could not clean up after a job")


def execute(command, folder, uid, seconds, stdin_text, file_bytes, processes):
    """Run one command as the slot user. Output goes to capped temporary files."""
    with tempfile.TemporaryFile(dir=WORK) as fin, \
         tempfile.TemporaryFile(dir=WORK) as fout, \
         tempfile.TemporaryFile(dir=WORK) as ferr:
        fin.write(stdin_text.encode())
        fin.seek(0)
        start = time.monotonic()
        process = subprocess.Popen(
            limited(command, int(seconds) + 1, file_bytes, processes),
            cwd=folder, stdin=fin, stdout=fout, stderr=ferr, user=uid, group=uid,
            extra_groups=[], env={**SANITIZER_ENV, "TMPDIR": folder}, start_new_session=True)
        timed_out = False
        try:
            process.wait(timeout=seconds)
        except subprocess.TimeoutExpired:
            timed_out = True
        if timed_out:
            process.kill()
        code = process.wait()
        kill_everything(uid)
        elapsed = int((time.monotonic() - start) * 1000)
        fout.seek(0)
        ferr.seek(0)
        out = fout.read(OUTPUT_BYTES).decode("utf-8", "replace")
        err = ferr.read(OUTPUT_BYTES).decode("utf-8", "replace")
    return code, timed_out, out, err, elapsed


def classify(code, timed_out, out, err):
    if timed_out or code == -signal.SIGXCPU:
        return "timeout"
    if code == -signal.SIGXFSZ or len(out) >= OUTPUT_BYTES:
        return "output_limit"
    if "hard rss limit" in err or "allocation-size-too-big" in err \
            or "exceeds maximum supported size" in err or "out-of-memory" in err:
        return "memory_limit"
    if code == -signal.SIGKILL:
        return "memory_limit"
    return "ok" if code == 0 else "crash"


def run_job(job):
    uid = SLOTS.get()
    folder = tempfile.mkdtemp(dir=WORK)
    try:
        for name, text in job["files"].items():
            if os.path.basename(name) != name or name.startswith("."):
                raise ValueError("bad file name")
            with open(os.path.join(folder, name), "w") as f:
                f.write(text)
        os.chmod(folder, 0o755)
        # The compiler writes into build/, the only place the slot user owns.
        build = os.path.join(folder, "build")
        os.mkdir(build)
        os.chown(build, uid, uid)

        command = ["g++", *FLAGS, *DEBUG_FLAGS, os.path.join("..", job["main"]),
                   "-o", "program"]
        code, timed_out, _, err, ms = execute(
            command, build, uid, COMPILE_SECONDS, "", 64 * 1024 * 1024, 32)
        if timed_out:
            err = "Compilation took longer than %d seconds and was stopped." % COMPILE_SECONDS
        result = {"compile": {"ok": code == 0 and not timed_out,
                              "stderr": err.replace("../", ""), "ms": ms}, "runs": []}
        if not result["compile"]["ok"]:
            return result

        for text in job["inputs"][:MAX_INPUTS]:
            code, timed_out, out, err, ms = execute(
                ["./program"], build, uid, RUN_SECONDS, text, OUTPUT_BYTES, 16)
            status = classify(code, timed_out, out, err)
            result["runs"].append({"status": status, "stdout": out, "stderr": err.replace("../", ""), "ms": ms})
            if status == "timeout":
                break  # do not make the learner wait for every slow test
        return result
    finally:
        kill_everything(uid)
        # Files in build/ belong to the slot user, so that user deletes them.
        subprocess.run(["find", os.path.join(folder, "build"), "-mindepth", "1", "-delete"],
                       user=uid, group=uid, extra_groups=[], stderr=subprocess.DEVNULL)
        shutil.rmtree(folder, ignore_errors=True)
        SLOTS.put(uid)


class Handler(BaseHTTPRequestHandler):
    def reply(self, status, data):
        body = json.dumps(data).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        self.reply(200, {"ok": True})

    def do_POST(self):
        size = int(self.headers.get("Content-Length", 0))
        if size > MAX_REQUEST:
            return self.reply(413, {"error": "request too large"})
        try:
            self.reply(200, run_job(json.loads(self.rfile.read(size))))
        except (KeyError, ValueError, TypeError) as error:
            self.reply(400, {"error": str(error)})
        except OSError as error:
            self.reply(500, {"error": str(error)})

    def log_message(self, *args):
        pass


class Server(socketserver.ThreadingMixIn, socketserver.UnixStreamServer):
    daemon_threads = True
    request_queue_size = 256

    def get_request(self):
        request, _ = super().get_request()
        return request, ("local", 0)


def become_init():
    """Process 1 must collect dead orphans, or they pile up as zombies.
    So process 1 only does that, and the real server runs in a child."""
    child = os.fork()
    if child == 0:
        return
    signal.signal(signal.SIGTERM, lambda *_: os._exit(0))
    while True:
        pid, status = os.wait()
        if pid == child:
            os._exit(os.waitstatus_to_exitcode(status) & 255)


if __name__ == "__main__":
    become_init()
    if os.path.exists(SOCKET):
        os.unlink(SOCKET)
    os.umask(0o077)  # the socket must not be reachable by slot users
    server = Server(SOCKET, Handler)
    os.umask(0o022)
    print("runner ready", flush=True)
    server.serve_forever()
