#include <unordered_map>
#include <vector>
using namespace std;

int mostCommon(const vector<int>& nums) {
    unordered_map<int, int> count;
    for (int x : nums) count[x]++;
    int best = nums[0];
    for (auto& [value, times] : count) {
        if (times > count.at(best) || (times == count.at(best) && value < best)) best = value;
    }
    return best;
}
