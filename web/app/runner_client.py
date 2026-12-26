"""Talks to the runner container over its Unix socket."""
import http.client
import json
import os
import socket

SOCKET = os.environ.get("RUNNER_SOCKET", "/run/heapbound/runner.sock")


class RunnerDown(Exception):
    pass


class UnixConnection(http.client.HTTPConnection):
    def connect(self):
        self.sock = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.sock.settimeout(self.timeout)
        self.sock.connect(SOCKET)


def run(files, main, inputs):
    """Compile `main` and run it once per input. See runner/server.py for the reply."""
    connection = UnixConnection("runner", timeout=180)
    try:
        connection.request("POST", "/run", json.dumps(
            {"files": files, "main": main, "inputs": inputs}))
        response = connection.getresponse()
        data = json.loads(response.read())
    except (OSError, http.client.HTTPException, ValueError) as error:
        raise RunnerDown(f"The code runner is not answering ({error}).") from error
    finally:
        connection.close()
    if response.status != 200:
        raise RunnerDown(f"The code runner reported a problem: {data.get('error')}")
    return data
