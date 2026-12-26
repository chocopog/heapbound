#include <vector>
using namespace std;

int goodStretches(const vector<int>& nums, int k, int limit) {
    int sum = 0, count = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        sum += nums[i];
        if (i >= k) sum -= nums[i - k];
        if (i >= k - 1 && sum >= limit) count++;
    }
    return count;
}
