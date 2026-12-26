#include <vector>
using namespace std;

int countRises(const vector<int>& nums) {
    int rises = 0;
    for (size_t i = 0; i + 1 < nums.size(); i++) {
        if (nums[i + 1] > nums[i]) rises++;
    }
    return rises;
}
