#include <algorithm>
#include <vector>
using namespace std;

int bestStretch(const vector<int>& nums) {
    int current = nums[0], best = nums[0];
    for (size_t i = 1; i < nums.size(); i++) {
        current += nums[i];  // TODO: extend, or start again?
        best = max(best, current);
    }
    return best;
}
