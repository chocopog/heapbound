#include <algorithm>
#include <vector>
using namespace std;

int closestTo(const vector<int>& nums, int x) {
    int i = lower_bound(nums.begin(), nums.end(), x) - nums.begin();
    if (i == (int)nums.size()) return nums.back();
    if (i == 0) return nums[0];
    return x - nums[i - 1] <= nums[i] - x ? nums[i - 1] : nums[i];
}
