#include <unordered_set>
#include <vector>
using namespace std;

bool zeroStretch(const vector<int>& nums) {
    unordered_set<int> seen = {0};
    int now = 0;
    for (int x : nums) {
        now += x;
        if (seen.count(now)) return true;
        seen.insert(now);
    }
    return false;
}
