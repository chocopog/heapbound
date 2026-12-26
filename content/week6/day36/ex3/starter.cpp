#include <numeric>
#include <vector>
using namespace std;

int balancePoint(const vector<int>& nums) {
    int total = accumulate(nums.begin(), nums.end(), 0);
    int left = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        // TODO: compare the two sides
        (void)total;  // delete this line
        left += nums[i];
    }
    return -1;
}
