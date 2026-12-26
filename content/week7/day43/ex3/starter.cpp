#include <string>
using namespace std;

bool mirror(const string& s, int left, int right) {
    // TODO: base case
    if (left < right && s[left] != s[right]) return false;
    return false;  // TODO: ask about the inside
}
