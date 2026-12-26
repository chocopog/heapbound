#include <vector>
using namespace std;

int searchFalling(const vector<int>& nums, int target) {
    int low = 0, high = (int)nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) return mid;
        // TODO: throw away the right half
        low++;  // replace this line
    }
    return -1;
}
