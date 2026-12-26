#include <string>
#include <unordered_map>
using namespace std;

bool samePattern(const string& a, const string& b) {
    unordered_map<char, char> there, back;
    for (size_t i = 0; i < a.size(); i++) {
        if (there.count(a[i]) && there[a[i]] != b[i]) return false;
        if (back.count(b[i]) && back[b[i]] != a[i]) return false;
        there[a[i]] = b[i];
        back[b[i]] = a[i];
    }
    return true;
}
