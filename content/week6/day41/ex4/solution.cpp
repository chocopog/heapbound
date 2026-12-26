#include <algorithm>
#include <unordered_map>
#include <vector>
using namespace std;

int harmony(const vector<int>& nums) {
    unordered_map<int, int> count;
    for (int x : nums) count[x]++;
    int best = 0;
    for (auto& [value, times] : count) {
        auto next = count.find(value + 1);
        if (next != count.end()) best = max(best, times + next->second);
    }
    return best;
}
