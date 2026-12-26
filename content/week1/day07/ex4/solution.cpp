#include <string>
using namespace std;

char mostCommon(const string& s) {
    int counts[26] = {};
    for (char c : s) counts[c - 'a']++;
    int best = 0;
    for (int i = 1; i < 26; i++) {
        if (counts[i] > counts[best]) best = i;
    }
    return char('a' + best);
}
