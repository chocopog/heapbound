#include <cstdlib>
#include <utility>
#include <vector>
using namespace std;

pair<int, int> closestNeighbours(const vector<int>& nums) {
    pair<int, int> best = {nums[0], nums[1]};
    for (size_t i = 1; i + 1 < nums.size(); i++) {
        if (abs(nums[i] - nums[i + 1]) < abs(best.first - best.second)) {
            best = {nums[i], nums[i + 1]};
        }
    }
    return best;
}
