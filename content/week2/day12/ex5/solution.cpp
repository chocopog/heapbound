#include <algorithm>
#include <vector>
using namespace std;

void rotateRight(vector<int>& nums, int k) {
    k %= (int)nums.size();
    reverse(nums.begin(), nums.end());
    reverse(nums.begin(), nums.begin() + k);
    reverse(nums.begin() + k, nums.end());
}
