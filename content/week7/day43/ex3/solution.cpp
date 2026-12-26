#include <string>
using namespace std;

bool mirror(const string& s, int left, int right) {
    if (left >= right) return true;
    if (s[left] != s[right]) return false;
    return mirror(s, left + 1, right - 1);
}
