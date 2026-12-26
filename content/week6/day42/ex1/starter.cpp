#include <vector>
using namespace std;

int peak(const vector<int>& nums) {
    int low = 0, high = nums.size() - 1;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] > nums[mid + 1]) high = mid - 1;
        else low = mid + 1;
    }
    return low;
}
