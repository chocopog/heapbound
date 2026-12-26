#include <string>
using namespace std;

bool isMirror(const string& s, int left, int right) {
    while (left < right) {
        if (s[left++] != s[right--]) return false;
    }
    return true;
}

bool nearlyMirror(const string& s) {
    int left = 0, right = (int)s.size() - 1;
    while (left < right) {
        if (s[left] != s[right]) {
            return isMirror(s, left + 1, right) || isMirror(s, left, right - 1);
        }
        left++;
        right--;
    }
    return true;
}
