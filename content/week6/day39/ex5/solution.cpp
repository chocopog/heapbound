#include <vector>
using namespace std;

int lowest(const vector<int>& nums) {
    int low = 0, high = (int)nums.size() - 1;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] <= nums.back()) high = mid;
        else low = mid + 1;
    }
    return nums[low];
}
