#include <string>
#include <unordered_map>
using namespace std;

bool canBuild(const string& word, const string& letters) {
    unordered_map<char, int> count;
    for (char c : letters) count[c]++;
    for (char c : word) {
        if (count[c] == 0) return false;
        count[c]--;
    }
    return true;
}
