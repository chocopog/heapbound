#include <vector>
using namespace std;

void rotateOne(vector<int>& nums) {
    if (nums.empty()) return;
    int last = nums.back();
    for (size_t i = nums.size() - 1; i > 0; i--) {
        nums[i] = nums[i - 1];
    }
    nums[0] = last;
}
