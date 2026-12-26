#include <stack>
#include <string>
using namespace std;

bool wellFormed(const string& text) {
    stack<char> expected;
    for (char c : text) {
        if (c == '(') expected.push(')');
        else if (c == '[') expected.push(']');
        else if (c == '{') expected.push('}');
        else {
            if (expected.empty() || expected.top() != c) return false;
            expected.pop();
        }
    }
    return expected.empty();
}
