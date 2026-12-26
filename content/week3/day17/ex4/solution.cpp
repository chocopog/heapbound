#include <vector>
using namespace std;

int* largest(vector<int>& nums) {
    if (nums.empty()) return nullptr;
    int* best = &nums[0];
    for (int& x : nums) {
        if (x > *best) best = &x;
    }
    return best;
}
