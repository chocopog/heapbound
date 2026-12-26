#include <vector>
using namespace std;

int countFrom(const vector<int>& nums, int i, int left) {
    if (i == (int)nums.size()) return left == 0 ? 1 : 0;
    return countFrom(nums, i + 1, left) + countFrom(nums, i + 1, left - nums[i]);
}

int countSums(const vector<int>& nums, int target) {
    return countFrom(nums, 0, target);
}
