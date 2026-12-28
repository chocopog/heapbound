"""Checks the course. Run it with ./heapbound check, or ./heapbound check 12 for one day.

For every exercise: the reference solution must pass all its tests with no compiler
warnings, and the starter code must NOT pass already. It also checks the content rules."""
import re
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, "/srv")
from app import content, grader  # noqa: E402

MAX_LESSON_WORDS = 900  # about ten minutes of careful reading


def check_exercise(exercise):
    problems = []
    tests = exercise["tests"]
    if not exercise["solution"].strip():
        return ["has no solution.cpp"]
    if not tests or any(set(t) != {"in", "out"} for t in tests):
        return ["tests.json must be a list of {\"in\", \"out\"}"]
    if exercise["kind"] == "predict":
        if len(tests) != 1:
            problems.append("a predict exercise needs exactly one test")
        if exercise["starter"] != exercise["solution"]:
            problems.append("a predict exercise needs starter.cpp and solution.cpp to be the same")
        if not exercise["explain"]:
            problems.append("a predict exercise needs an explain line")
    elif len(tests) < 3:
        problems.append("needs at least 3 tests")
    elif not exercise["hints"]:
        problems.append("needs at least one hint")

    report = grader.grade_code(exercise, exercise["solution"])
    if not report["compile"]["ok"]:
        return problems + ["solution does not compile:\n" + report["compile"]["stderr"]]
    if report["compile"]["stderr"]:
        problems.append("solution has compiler warnings:\n" + report["compile"]["stderr"])
    for number, test in enumerate(report["tests"], 1):
        if not test["ok"]:
            problems.append(f"solution fails test {number} ({test['status']}): input {test['input']!r}, "
                            f"expected {test['expected']!r}, got {test['actual']!r} {test.get('stderr', '')[:300]}")
            break  # one failing test is enough to go looking
    if exercise["kind"] != "predict" and exercise["starter"].strip():
        if grader.grade_code(exercise, exercise["starter"])["ok"]:
            problems.append("the starter code already passes every test")
    # An answer promised in the text must be the expected output of some test.
    outputs = {grader.clean(t["out"]) for t in tests}
    for promised in re.findall(r"the answer is `([^`]+)`", exercise["prompt"]):
        if promised not in outputs:
            problems.append(f"the text says the answer is {promised!r}, but no test expects that")
    if exercise["kind"] in ("fix", "gap") and not exercise["starter"].strip():
        problems.append("needs a starter.cpp")
    return problems


def unexplained(day):
    """Exercises without an explanation. A predict exercise may use its explain line."""
    return [e for e in day["exercises"] if not content.exercise(e)["explain"]]


def check_day(day):
    problems = []
    # Explanations are being written day by day. Once a day has one, it needs them all.
    if any(content.exercise(e)["explain"] for e in day["exercises"]
           if content.exercise(e)["kind"] != "predict"):
        problems += [f"{e} needs an explain.md" for e in unexplained(day)]
    words = len(re.sub(r"```.*?```", "", day["body"], flags=re.S).split())
    if words > MAX_LESSON_WORDS:
        problems.append(f"lesson has {words} words, the limit is {MAX_LESSON_WORDS}")
    if day["type"] == "lesson":
        kinds = [content.exercise(e)["kind"] for e in day["exercises"]]
        if kinds != sorted(kinds, key=content.KINDS.index):
            problems.append(f"exercises are out of order: {kinds}")
        if "```cpp" not in day["body"]:
            problems.append("lesson has no worked example")
    elif day["type"] == "boss" and not day["boss"]:
        problems.append("boss has no name")
    if any("url" not in p or not p["url"].startswith("https://leetcode.com/problems/") for p in day["practice"]):
        problems.append("practice lines must look like: practice: Name | https://leetcode.com/problems/...")
    return problems


def main():
    days = content.days()
    if len(sys.argv) > 1:
        days = {int(sys.argv[1]): days[int(sys.argv[1])]}
    exercises = [content.exercise(e) for d in days.values() for e in d["exercises"]]
    failures = [(f"day {d['day']}", p) for d in days.values() for p in check_day(d)]
    with ThreadPoolExecutor(4) as pool:
        for exercise, problems in zip(exercises, pool.map(check_exercise, exercises)):
            failures += [(exercise["id"], p) for p in problems]
    for where, problem in failures:
        print(f"FAIL {where}: {problem}")
    missing = {d["day"]: len(unexplained(d)) for d in days.values() if unexplained(d)}
    if missing:
        print(f"Still to write: {sum(missing.values())} explanations, on {len(missing)} days.")
    bad = {where for where, _ in failures}
    print(f"{len(days)} days, {len(exercises)} exercises, {len(bad)} with problems.")
    sys.exit(bool(failures))


if __name__ == "__main__":
    main()
