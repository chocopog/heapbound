#include <unordered_set>
#include <vector>
using namespace std;

int missing(const vector<int>& nums) {
    unordered_set<int> have(nums.begin(), nums.end());
    int n = nums.size();
    for (int x = 0; x <= n; x++) {
        if (!have.count(x)) return x;
    }
    return -1;
}
