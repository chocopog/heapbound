#include <string>
using namespace std;

bool isMirror(const string& s) {
    int left = 0, right = int(s.size()) - 1;
    while (left < right) {
        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}
