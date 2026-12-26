#include <unordered_map>
#include <vector>
using namespace std;

bool nearRepeat(const vector<int>& nums, int k) {
    unordered_map<int, int> last;
    for (int i = 0; i < (int)nums.size(); i++) {
        // TODO: return true if nums[i] was seen at most k steps ago
        (void)k;  // delete this line
        last[nums[i]] = i;
    }
    return false;
}
