#include <string>
#include <unordered_set>
using namespace std;

bool allLetters(const string& s) {
    unordered_set<char> seen;
    for (char c : s) {
        if (c >= 'a' && c <= 'z') seen.insert(c);
    }
    return seen.size() == 26;
}
