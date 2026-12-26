#include <vector>
using namespace std;

int goodStretches(const vector<int>& nums, int k, int limit) {
    int sum = 0, count = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        // TODO: one enters, one leaves, then check the full window
        (void)sum, (void)k, (void)limit;  // delete this line
    }
    return count;
}
