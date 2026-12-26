#include <algorithm>
#include <vector>
using namespace std;

int sumFor(const vector<int>& nums, int divisor) {
    int sum = 0;
    for (int x : nums) sum += (x + divisor - 1) / divisor;
    return sum;
}

int smallestDivisor(const vector<int>& nums, int limit) {
    int low = 1, high = *max_element(nums.begin(), nums.end());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (sumFor(nums, mid) <= limit) high = mid;
        else low = mid + 1;
    }
    return low;
}
