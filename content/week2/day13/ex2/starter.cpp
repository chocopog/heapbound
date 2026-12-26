#include <algorithm>
#include <vector>
using namespace std;

bool hasDuplicate(vector<int> nums) {
    for (size_t i = 0; i + 1 < nums.size(); i++) {
        if (nums[i] == nums[i + 1]) return true;
    }
    return false;
}
