#include <algorithm>
#include <vector>
using namespace std;

int smallestGap(vector<int> nums) {
    sort(nums.begin(), nums.end());
    int best = nums[1] - nums[0];
    for (size_t i = 1; i + 1 < nums.size(); i++) {
        best = min(best, nums[i + 1] - nums[i]);
    }
    return best;
}
