#include <unordered_map>
#include <vector>
using namespace std;

bool hasPair(const vector<int>& nums, int target) {
    unordered_map<int, bool> seen;
    for (int x : nums) {
        seen[x] = true;
        if (seen.count(target - x)) return true;
    }
    return false;
}
