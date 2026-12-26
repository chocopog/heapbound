#include <algorithm>
#include <vector>
using namespace std;

int longestClimb(const vector<int>& nums) {
    int left = 0, right = 0, best = 0;
    while (right < (int)nums.size()) {
        if (right > left && nums[right] <= nums[right - 1]) {
            left = right - 1;
        } else {
            best = max(best, right - left);
            right++;
        }
    }
    return best;
}
