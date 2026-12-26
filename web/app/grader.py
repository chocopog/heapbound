"""Decides whether a submission is right."""
from . import content, errors, runner_client

SHOWN_TEXT = 2000


def clean(text):
    """Ignore trailing spaces and blank lines at the end, like most judges do."""
    return "\n".join(line.rstrip() for line in text.rstrip().splitlines())


def files_for(exercise, code):
    """A harness, when there is one, includes solution.cpp and calls the learner's function."""
    files = {"solution.cpp": code}
    if exercise["harness"]:
        files["harness.cpp"] = exercise["harness"]
        for helper in (content.ROOT / "common").glob("*.h"):
            files[helper.name] = helper.read_text()
        return files, "harness.cpp"
    return files, "solution.cpp"


def grade_prediction(exercise, answer):
    ok = clean(answer) == clean(exercise["tests"][0]["out"])
    return {"ok": ok, "passed": int(ok), "total": 1, "compile": None, "tests": []}


def grade_code(exercise, code):
    files, main = files_for(exercise, code)
    tests = exercise["tests"]
    result = runner_client.run(files, main, [t["in"] for t in tests])
    compiled = result["compile"]
    compiled["explained"] = errors.explain_compiler(compiled["stderr"])
    report = []
    for number, test in enumerate(tests):
        if number >= len(result["runs"]):
            if compiled["ok"]:
                report.append({"input": test["in"], "expected": test["out"], "actual": "",
                               "status": "skipped", "ok": False, "note": "Not run, because an earlier test timed out."})
            continue
        run = result["runs"][number]
        ok = run["status"] == "ok" and clean(run["stdout"]) == clean(test["out"])
        report.append({
            "input": test["in"][:SHOWN_TEXT], "expected": test["out"][:SHOWN_TEXT],
            "actual": run["stdout"][:SHOWN_TEXT], "ok": ok, "ms": run["ms"],
            "status": "wrong" if run["status"] == "ok" and not ok else run["status"],
            "note": errors.explain_run(run), "stderr": run["stderr"][:4000]})
    passed = sum(t["ok"] for t in report)
    return {"ok": passed == len(tests), "passed": passed, "total": len(tests),
            "compile": compiled, "tests": report}


def grade(exercise, answer):
    if exercise["kind"] == "predict":
        return grade_prediction(exercise, answer)
    return grade_code(exercise, answer)
