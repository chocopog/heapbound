#include <string>
#include <unordered_map>
using namespace std;

int firstUnique(const string& s) {
    unordered_map<char, int> count;
    for (char c : s) count[c]++;
    for (int i = 0; i < (int)s.size(); i++) {
        // TODO: return i if this letter appears only once
    }
    return -1;
}
