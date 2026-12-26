#include <algorithm>
#include <string>
#include <vector>
using namespace std;

int sameAfterChanges(const string& s, int k) {
    vector<int> count(26, 0);
    int left = 0, best = 0;
    for (int right = 0; right < (int)s.size(); right++) {
        count[s[right] - 'A']++;
        while (right - left + 1 - *max_element(count.begin(), count.end()) > k) {
            count[s[left] - 'A']--;
            left++;
        }
        best = max(best, right - left + 1);
    }
    return best;
}
