#include <algorithm>
#include <unordered_map>
#include <vector>
using namespace std;

int twoBaskets(const vector<int>& fruits) {
    unordered_map<int, int> count;
    int left = 0, best = 0;
    for (int right = 0; right < (int)fruits.size(); right++) {
        count[fruits[right]]++;
        while (count.size() > 2) {
            int out = fruits[left++];
            if (--count[out] == 0) count.erase(out);
        }
        best = max(best, right - left + 1);
    }
    return best;
}
