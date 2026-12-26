#include <stack>
#include <string>
using namespace std;

bool balanced(const string& text) {
    stack<char> s;
    for (char c : text) {
        if (c == '(') {
            s.push(c);
        } else {
            if (s.empty()) return false;
            s.pop();
        }
    }
    return s.empty();
}
