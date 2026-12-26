#include <algorithm>
#include <vector>
using namespace std;

int spread(const vector<int>& nums) {
    return *max_element(nums.begin(), nums.end()) - *min_element(nums.begin(), nums.end());
}
