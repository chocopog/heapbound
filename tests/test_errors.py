"""Typical beginner crashes must get a useful explanation. Uses the real runner."""
import pytest

from app import errors, runner_client

HEAD = "#include <bits/stdc++.h>\nusing namespace std;\nstruct Node { int val; Node* next; };\nint main() {\n"
CRASHES = {
    "vector<int> v={1,2,3}; cout<<v[v.size()];": "index that does not exist",
    "vector<int> v; cout<<v[0];": "index that does not exist",
    'string t="abc"; cout<<t[9];': "index that does not exist",
    "int a[3]={}; int i=3; cout<<a[i];": "index outside an array",
    "vector<int> v; cout<<v.back();": "empty container",
    "stack<int> s; cout<<s.top();": "empty container",
    "queue<int> q; q.pop();": "empty container",
    "Node* n=nullptr; cout<<n->val;": "null pointer",
    "vector<int> v={1}; auto it=v.begin(); for(int i=0;i<99;i++)v.push_back(i); cout<<*it;": "after it was freed",
    "int z=0; cin>>z; cout<<5/z;": "divided by zero",
    'cout<<stoi("abc");': "stoi()",
}


@pytest.mark.parametrize("code", CRASHES)
def test_crash_is_explained_with_its_line(code):
    run = runner_client.run({"solution.cpp": HEAD + code + "\n}"}, "solution.cpp", ["0\n"])["runs"][0]
    plain = errors.explain_run(run)
    assert CRASHES[code] in plain, run["stderr"]
    assert plain.startswith("Line 5: "), run["stderr"]


@pytest.mark.parametrize("code, line, words", [
    ("int main() {\n  int x = 5\n  return x;\n}", 3, "semicolon"),
    ("#include <iostream>\nint main() { cout << 1; }", 2, "namespace std"),
    ("int main() { return y; }", 1, "does not exist here"),
    ("int main() { int x = 1; if (x = 2) return 0; }", 1, "assigns"),
    ("class A { int x = 0; };\nint main() { A a; return a.x; }", 2, "outside the class"),
    ("struct A { virtual int f() = 0; };\nint main() { A a; }", 2, "pure virtual"),
    ("#include <memory>\nint main() { auto p = std::make_unique<int>(1); auto q = p; }", 2, "must not be copied"),
    ("struct A { int f() { return 1; } };\nint g(const A& a) { return a.f(); }\nint main() {}", 2, "Put const after"),
])
def test_compiler_message_is_explained(code, line, words):
    result = runner_client.run({"solution.cpp": code}, "solution.cpp", [""])["compile"]
    first = errors.explain_compiler(result["stderr"])[0]
    assert first["line"] == line and words in first["plain"], result["stderr"]


def test_missing_virtual_destructor_is_explained():
    code = "struct A { int x = 0; };\nstruct B : A { int y[9] = {}; };\nint main() { A* a = new B; delete a; }"
    run = runner_client.run({"solution.cpp": code}, "solution.cpp", [""])["runs"][0]
    assert "virtual destructor" in errors.explain_run(run), run["stderr"]
