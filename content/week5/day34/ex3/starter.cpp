#include <algorithm>
#include <vector>
using namespace std;

int shortest(const vector<int>& nums, int target) {
    int left = 0, sum = 0, best = nums.size() + 1;
    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];
        // TODO: while it is enough, measure and shrink
        (void)left, (void)target;  // delete this line
    }
    return best > (int)nums.size() ? 0 : best;
}
