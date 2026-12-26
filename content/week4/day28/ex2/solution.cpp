#include <string>
using namespace std;

string typed(const string& keys) {
    string text;
    for (char c : keys) {
        if (c != '#') text.push_back(c);
        else if (!text.empty()) text.pop_back();
    }
    return text;
}

bool sameAfterTyping(const string& a, const string& b) {
    return typed(a) == typed(b);
}
