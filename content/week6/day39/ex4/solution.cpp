#include <vector>
using namespace std;

int firstAtLeast(const vector<int>& nums, int target) {
    int low = 0, high = nums.size();
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] >= target) high = mid;
        else low = mid + 1;
    }
    return low;
}

int howMany(const vector<int>& nums, int x) {
    return firstAtLeast(nums, x + 1) - firstAtLeast(nums, x);
}
