#include <unordered_map>
#include <vector>
using namespace std;

bool hasPair(const vector<int>& nums, int target) {
    unordered_map<int, bool> seen;
    for (int x : nums) {
        if (seen.count(target - x)) return true;
        seen[x] = true;
    }
    return false;
}
