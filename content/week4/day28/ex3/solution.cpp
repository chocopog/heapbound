#include <algorithm>
#include <unordered_set>
#include <vector>
using namespace std;

int longestStreak(const vector<int>& nums) {
    unordered_set<int> have(nums.begin(), nums.end());
    int best = 0;
    for (int x : have) {
        if (have.count(x - 1)) continue;
        int length = 1;
        while (have.count(x + length)) length++;
        best = max(best, length);
    }
    return best;
}
