#include <cctype>
#include <stack>
#include <string>
#include <utility>
using namespace std;

string unpack(const string& s) {
    stack<pair<string, int>> waiting;
    string text;
    int number = 0;
    for (char c : s) {
        if (isdigit(c)) {
            number = number * 10 + (c - '0');
        } else if (c == '[') {
            waiting.push({text, number});
            text = "";
            number = 0;
        } else if (c == ']') {
            auto [before, times] = waiting.top();
            waiting.pop();
            string inside = text;
            text = before;
            for (int i = 0; i < times; i++) text += inside;
        } else {
            text += c;
        }
    }
    return text;
}
