#include <vector>
using namespace std;

int looks(const vector<int>& nums, int target) {
    int low = 0, high = (int)nums.size() - 1, count = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        count++;
        if (nums[mid] == target) return count;
        if (nums[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return count;
}
