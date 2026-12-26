#include <algorithm>
#include <unordered_map>
#include <vector>
using namespace std;

int longestWithSum(const vector<int>& nums, int k) {
    unordered_map<int, int> first;
    first[0] = -1;
    int now = 0, best = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        now += nums[i];
        if (first.count(now - k)) best = max(best, i - first[now - k]);
        if (!first.count(now)) first[now] = i;
    }
    return best;
}
