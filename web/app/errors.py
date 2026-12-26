"""Plain-English explanations. Just patterns, tried from top to bottom: add your own."""
import re

COMPILER = [
    (r"static assertion failed: (.+)", "The tests check this rule at compile time: {0}."),
    (r"'(.+?)' is (private|protected) within this context", "{0} is {1}, so code outside the class cannot touch it. Use a public method instead."),
    (r"cannot declare variable .* abstract type|invalid new-expression of abstract class|invalid abstract", "This class still has a pure virtual method (= 0) without a body. Override every one of them, with exactly the same signature."),
    (r"marked 'override', but does not override", "No virtual method in the base class has exactly this signature. Compare the name, the parameters and the const at the end."),
    (r"use of deleted function", "You are copying something that must not be copied, such as a unique_ptr. Pass it by reference, or hand it over with std::move."),
    (r"passing '.+' as 'this' argument discards qualifiers", "You call a method on a const object, but the method does not promise to leave it alone. Put const after its parameter list."),
    (r"expected ';' after (class|struct) definition", "A class or struct definition ends with a semicolon after its closing brace."),
    (r"^undefined (\w+)$", "The tests use {0}, but your code does not define it. Check that the name and the parameters match the task exactly."),
    (r"expected '?;'? before|expected ';' (?:at end|after)|expected ',' or ';' before", "A semicolon is missing. It usually belongs at the end of the line just above the one named here."),
    (r"expected '\}' at end of input", "A closing brace } is missing. Count your { and } pairs, starting from the last function."),
    (r"expected '\)' before", "A closing parenthesis ) is missing, or something is in the wrong place inside the brackets."),
    (r"expected unqualified-id|expected declaration before", "There is code where only a declaration can go. Often one } too many closed your function early."),
    (r"expected primary-expression before '(.+?)'", "The compiler wanted a value just before {0}, but found none. Look for a missing operand or an extra symbol."),
    (r"'(cout|cin|endl|string|vector|pair|sort|map|unordered_map|unordered_set|stack|queue|swap|max|min|reverse|getline)' (was not declared|does not name|has not been declared)", "{0} lives in namespace std. Put std:: in front of it, or write using namespace std; below your includes. It also needs the right #include."),
    (r"'(.+?)' was not declared in this scope", "The name {0} does not exist here. Check the spelling, and check that it was declared before this line and inside the same { }."),
    (r"'(.+?)' is not a member of 'std'", "std has no {0} yet. You are probably missing its #include, or the name is misspelled."),
    (r"no member named '(.+?)'|has no member named '(.+?)'", "This type has no member called {0}. Check the spelling, or look up what the container offers."),
    (r"redeclaration of '(.+?)'|redefinition of '(.+?)'", "{0} is defined twice in the same place. Rename one, or drop the type to reuse the first."),
    (r"no matching function for call to '(.+?)'", "You called {0}, but no version accepts those arguments. Compare the number and the types of what you pass."),
    (r"too (few|many) arguments to function '(.+?)'", "You passed too {0} arguments to {1}. Compare the call with the function's first line."),
    (r"undefined reference to `?main'", "There is no main function. Every full program needs int main()."),
    (r"undefined reference to [`'](.+?)'", "{0} was declared or called, but its body was never written, or its name or parameters differ slightly."),
    (r"conflicting declaration|ambiguating new declaration", "The same name is declared with two different types. Check that the function's return type matches the one asked for."),
    (r"binding reference of type '(.+?)' to '(.+?)' discards qualifiers|discards qualifiers", "You are trying to change something marked const, or to hand it to code that could change it."),
    (r"assignment of read-only|increment of read-only|decrement of read-only", "That variable is const, so it cannot be changed."),
    (r"cannot bind non-const lvalue reference", "A parameter with & needs a real variable. A plain value or temporary will not do, unless the parameter is const &."),
    (r"invalid conversion from '(.+?)' to '(.+?)'", "A {0} cannot be turned into a {1} on its own. Check the types on both sides."),
    (r"cannot convert '(.+?)' to '(.+?)'", "A {0} was given where a {1} is needed."),
    (r"no match for 'operator(.+?)'", "The operator {0} does not work between these two types. Print or compare one element instead of a whole container."),
    (r"void value not ignored|return-statement with a value, in function returning 'void'", "A void function gives nothing back, so you cannot use or return a value there."),
    (r"lvalue required as left operand", "The left side of = must be a variable. Did you mean == ?"),
    (r"break statement not within loop", "break only works inside a loop or switch. Check where your braces close."),
    (r"'else' without a previous 'if'", "This else has no if. Often a stray ; after if (...) or a missing } is the cause."),
    (r"No such file or directory", "That #include names a header that does not exist. Check its spelling."),
    (r"missing terminating (\S) character", "A quote was opened but never closed on this line."),
    (r"invalid types '(.+?)' for array subscript", "You used [ ] on something that is not an array, vector or string."),
    (r"Compilation took longer", "The compiler ran out of time. This is rare: look for a template or #include that repeats itself."),
    # warnings
    (r"no return statement in function returning non-void|control reaches end of non-void", "Warning: some path through this function ends without a return, so the caller gets garbage."),
    (r"comparison of integer expressions of different signedness", "Warning: you compare an int with an unsigned size. It works for small positive numbers; use size_t or (int)v.size() to be safe."),
    (r"suggest parentheses around assignment", "Warning: = inside a condition assigns. You probably meant ==."),
    (r"'(.+?)' is used uninitialized|'(.+?)' may be used uninitialized", "Warning: {0} is read before it gets a value. Give it one when you declare it."),
    (r"unused variable '(.+?)'|unused parameter '(.+?)'", "Warning: {0} is never used. Harmless, but maybe you meant to use it."),
    (r"statement has no effect", "Warning: this line does nothing. Did you write == where you meant = ?"),
]

RUNTIME = [
    (r"new-delete-type-mismatch", "An object was deleted through a pointer to its base class, but the base class has no virtual destructor."),
    (r"Assertion '!this->empty\(\)' failed", "You called top(), front(), back() or pop() on an empty container. Check empty() first."),
    (r"Assertion '__\w+ <=? (this->)?size\(\)' failed", "You used an index that does not exist. The last valid index is size() - 1, and an empty container has no valid index at all."),
    (r"Assertion '.*' failed", "A check inside the standard library failed: a function got something it cannot work with, such as an iterator that is not valid any more."),
    (r"invalid_argument", "stoi() was given a text that does not start with a number."),
    (r"heap-buffer-overflow|container-overflow", "You read or wrote past the end of a vector, string or new[] block. Check your loop limits: the last valid index is size - 1."),
    (r"stack-buffer-overflow|index (-?\d+) out of bounds", "You used an index outside an array. The last valid index is size - 1."),
    (r"heap-use-after-free", "You used memory after it was freed. With a vector, push_back or erase can make older iterators and references invalid."),
    (r"stack-use-after-(return|scope)", "You kept a pointer or reference to a local variable that no longer exists."),
    (r"attempting double-free", "The same memory was deleted twice."),
    (r"detected memory leaks", "Something made with new was never deleted."),
    (r"alloc-dealloc-mismatch", "new must be matched with delete, and new[] with delete[]."),
    (r"stack-overflow", "The recursion never stopped. Check that the base case exists and that each call moves towards it."),
    (r"null pointer|address 0x0000000000", "You used a null pointer. Check for nullptr before you use -> or *."),
    (r"signed integer overflow", "A number grew too big for int. Use long long, or rearrange the maths."),
    (r"division by zero", "You divided by zero, or took % 0."),
    (r"attempt to .*empty|SEGV", "The program touched memory it does not own. Common causes: top() or front() on an empty container, a bad index, or a bad pointer."),
    (r"std::out_of_range", "at(), substr() or stoi() was given a position or value that is out of range."),
    (r"terminate called", "An exception was thrown and nothing caught it. The raw message names it."),
    (r"runtime error", "The program did something C++ does not allow. The raw message names the line."),
]


def fill(template, match):
    groups = [g for g in match.groups() if g is not None]
    for index, text in enumerate(groups):
        template = template.replace("{%d}" % index, f"‘{text}’")
    return template


def explain_compiler(stderr):
    """One entry per error line, at most six: {line, message, plain}."""
    found, seen = [], set()
    text = stderr.replace("‘", "'").replace("’", "'")
    for line in text.splitlines():
        located = re.match(r"(\S+?):(\d+):(?:\d+:)? (?:fatal )?(error|warning): (.*)", line)
        if located:
            number, level, message = int(located[2]), located[3], located[4]
            missing = re.search(r"'(\w+)' was not declared", message)
            if not located[1].endswith("solution.cpp"):
                number = None  # the line is in the test code, not in yours
                if missing:
                    message = f"undefined {missing[1]}"
        elif "undefined reference" in line or "Compilation took" in line:
            number, level, message = None, "error", line
        else:
            continue
        plain = next((fill(t, m) for p, t in COMPILER if (m := re.search(p, message))),
                     "No plain explanation for this one yet. Read the raw message, starting with its first line.")
        if (number, plain) not in seen:
            seen.add((number, plain))
            found.append({"line": number, "level": level, "message": message, "plain": plain})
    found.sort(key=lambda e: e["level"] != "error")
    return found[:6]


def explain_run(run):
    if run["status"] == "timeout":
        return "Stopped after 2 seconds. Look for a loop that never ends, or a method that is too slow for this input."
    if run["status"] == "output_limit":
        return "Stopped because it printed too much. A loop is probably printing forever."
    if run["status"] == "memory_limit":
        return "Stopped because it used more than 256 MB. A container is probably growing without end."
    if run["status"] == "crash":
        plain = next((t for p, t in RUNTIME if re.search(p, run["stderr"])),
                     "The program ended with an error. If main returned a number other than 0, return 0 instead.")
        place = re.search(r"solution\.cpp:(\d+)", run["stderr"])
        return f"Line {place[1]}: {plain}" if place else plain
    return ""
