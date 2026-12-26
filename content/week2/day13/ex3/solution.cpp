#include <algorithm>
#include <cstdlib>
#include <vector>
using namespace std;

vector<int> byDistance(vector<int> nums) {
    sort(nums.begin(), nums.end(), [](int a, int b) {
        if (abs(a) != abs(b)) return abs(a) < abs(b);
        return a < b;
    });
    return nums;
}
