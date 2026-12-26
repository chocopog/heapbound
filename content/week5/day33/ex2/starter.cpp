#include <algorithm>
#include <string>
using namespace std;

bool isVowel(char c) { return string("aeiou").find(c) != string::npos; }

int mostVowels(const string& s, int k) {
    int count = 0, best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (isVowel(s[i])) count++;
        if (i >= k && isVowel(s[i - k + 1])) count--;
        best = max(best, count);
    }
    return best;
}
