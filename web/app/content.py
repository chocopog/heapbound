"""Reads the course from content/. Files are re-read when they change."""
import json
import os
import re
from pathlib import Path

ROOT = Path(os.environ.get("HEAPBOUND_CONTENT", "content"))
KINDS = ("predict", "fix", "gap", "write")
_cache = {"stamp": None, "days": {}, "exercises": {}}


def parse(path):
    """Split a Markdown file into its header (a dict) and its body.

    The header is `key: value` lines between two `---` lines.
    A key that appears more than once (such as `hint`) becomes a list."""
    text = path.read_text()
    match = re.match(r"---\n(.*?)\n---\n(.*)", text, re.S)
    if not match:
        raise ValueError(f"{path} must start with a --- header")
    header = {}
    for line in match[1].splitlines():
        if not line.strip():
            continue
        key, _, val = line.partition(":")
        header.setdefault(key.strip(), []).append(val.strip())
    return header, match[2].strip()


def read_exercise(folder, day):
    header, prompt = parse(folder / "prompt.md")
    kind = header["kind"][0]
    if kind not in KINDS:
        raise ValueError(f"{folder}: unknown kind {kind}")

    def read(name):
        path = folder / name
        return path.read_text() if path.exists() else ""
    return {
        "id": f"d{day:02d}{folder.name}", "day": day, "kind": kind, "title": header["title"][0],
        "prompt": prompt, "hints": header.get("hint", []),
        "explain": read("explain.md").strip() or header.get("explain", [""])[0],
        "starter": read("starter.cpp"), "solution": read("solution.cpp"),
        "harness": read("harness.cpp"), "tests": json.loads(read("tests.json")),
    }


def load():
    files = sorted(p for p in ROOT.rglob("*") if p.is_file())
    stamp = [(str(p), p.stat().st_mtime_ns) for p in files]
    if stamp == _cache["stamp"]:
        return _cache
    days, exercises = {}, {}
    for lesson in sorted(ROOT.glob("week*/day*/lesson.md")):
        number = int(lesson.parent.name[3:])
        header, body = parse(lesson)
        found = [read_exercise(f, number) for f in sorted(lesson.parent.glob("ex*"))]
        days[number] = {
            "day": number, "title": header["title"][0], "topic": header["topic"][0],
            "type": header.get("type", ["lesson"])[0],  # lesson, boss or mock
            "boss": header.get("boss", [""])[0], "body": body,
            "practice": [dict(zip(("name", "url"), p.split(" | "))) for p in header.get("practice", [])],
            "exercises": [e["id"] for e in found],
        }
        exercises.update({e["id"]: e for e in found})
    _cache.update(stamp=stamp, days=days, exercises=exercises)
    return _cache


def days():
    return load()["days"]


def exercise(ex_id):
    return load()["exercises"].get(ex_id)
