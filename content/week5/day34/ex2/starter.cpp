#include <algorithm>
#include <string>
#include <unordered_set>
using namespace std;

int longestUnique(const string& s) {
    unordered_set<char> window;
    int left = 0, best = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        if (window.count(s[right])) {
            window.erase(s[left]);
            left++;
        }
        window.insert(s[right]);
        best = max(best, right - left);
    }
    return best;
}
