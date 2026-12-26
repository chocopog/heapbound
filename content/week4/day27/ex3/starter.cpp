#include <stack>
#include <vector>
using namespace std;

vector<int> nextSmaller(const vector<int>& nums) {
    vector<int> answer(nums.size(), -1);
    stack<int> waiting;
    for (int i = 0; i < (int)nums.size(); i++) {
        // TODO: answer everyone who was waiting for nums[i]
        waiting.push(i);
    }
    return answer;
}
