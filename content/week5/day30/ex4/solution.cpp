#include <vector>
using namespace std;

vector<int> sortedSquares(const vector<int>& nums) {
    int left = 0, right = (int)nums.size() - 1;
    vector<int> result(nums.size());
    for (int place = right; place >= 0; place--) {
        int a = nums[left] * nums[left], b = nums[right] * nums[right];
        if (a > b) {
            result[place] = a;
            left++;
        } else {
            result[place] = b;
            right--;
        }
    }
    return result;
}
