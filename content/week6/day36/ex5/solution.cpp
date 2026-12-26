#include <algorithm>
#include <string>
using namespace std;

int bestCut(const string& s) {
    int ones = count(s.begin(), s.end(), '1');
    int zeros = 0, best = 0;
    for (size_t i = 0; i + 1 < s.size(); i++) {
        if (s[i] == '0') zeros++;
        else ones--;
        best = max(best, zeros + ones);
    }
    return best;
}
