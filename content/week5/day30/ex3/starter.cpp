#include <cctype>
#include <string>
using namespace std;

bool mirrorSentence(const string& s) {
    int left = 0, right = (int)s.size() - 1;
    while (left < right) {
        // TODO: skip characters that are not letters or digits
        if (tolower(s[left]) != tolower(s[right])) return false;
        left++;
        right--;
    }
    return true;
}
