#include <vector>
using namespace std;

vector<int> wrongList(const vector<int>& nums) {
    int n = nums.size();
    vector<int> count(n + 1, 0);
    for (int x : nums) count[x]++;
    int twice = 0, missing = 0;
    for (int x = 1; x <= n; x++) {
        if (count[x] == 2) twice = x;
        if (count[x] == 0) missing = x;
    }
    return {twice, missing};
}
