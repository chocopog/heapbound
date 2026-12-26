#include <unordered_map>
#include <vector>
using namespace std;

int countStretches(const vector<int>& nums, int k) {
    unordered_map<int, int> seen;
    seen[0] = 1;
    int now = 0, count = 0;
    for (int x : nums) {
        now += x;
        if (seen.count(now - k)) count += seen[now - k];
        seen[now]++;
    }
    return count;
}
