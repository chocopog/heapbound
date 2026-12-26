#include <algorithm>
#include <cstdlib>
#include <vector>
using namespace std;

vector<int> byDistance(vector<int> nums) {
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return a < b;  // TODO: compare the distances first
    });
    return nums;
}
