#include <unordered_map>
#include <vector>
using namespace std;

int equalPairs(const vector<int>& nums) {
    unordered_map<int, int> count;
    int pairs = 0;
    for (int x : nums) {
        pairs += count[x];
        count[x]++;
    }
    return pairs;
}
