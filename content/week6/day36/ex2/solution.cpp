#include <vector>
using namespace std;

vector<int> answer(const vector<int>& nums, const vector<vector<int>>& asks) {
    vector<int> prefix(nums.size() + 1, 0);
    for (size_t i = 0; i < nums.size(); i++) prefix[i + 1] = prefix[i] + nums[i];
    vector<int> result;
    for (const vector<int>& ask : asks) {
        result.push_back(prefix[ask[1] + 1] - prefix[ask[0]]);
    }
    return result;
}
