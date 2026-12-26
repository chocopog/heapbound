#include <utility>
#include <vector>
using namespace std;

pair<int, int> smallest(const vector<int>& nums) {
    pair<int, int> best = {nums[0], 0};
    for (int i = 1; i < (int)nums.size(); i++) {
        if (nums[i] <= best.first) {
            best.first = nums[i];
        }
    }
    return best;
}
