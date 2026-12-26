#include <vector>
using namespace std;

int insertPosition(const vector<int>& nums, int target) {
    int low = 0, high = (int)nums.size() - 1;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] > target) high = mid;
        else low = mid + 1;
    }
    return low;
}
