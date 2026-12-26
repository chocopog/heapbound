#include <unordered_map>
#include <vector>
using namespace std;

int divisible(const vector<int>& nums, int k) {
    unordered_map<int, int> seen;
    seen[0] = 1;
    int now = 0, count = 0;
    for (int x : nums) {
        now = (now + x) % k;
        count += seen[now];
        seen[now]++;
    }
    return count;
}
