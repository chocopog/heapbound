#include <string>
#include <unordered_set>
using namespace std;

bool allLetters(const string& s) {
    unordered_set<char> seen;
    for (char c : s) {
        // TODO: store small letters only
        (void)c;  // delete this line
    }
    return seen.size() == 26;
}
