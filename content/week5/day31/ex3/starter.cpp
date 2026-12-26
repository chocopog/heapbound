#include <vector>
using namespace std;

int removeValue(vector<int>& nums, int x) {
    int write = 0;
    for (int read = 0; read < (int)nums.size(); read++) {
        // TODO: keep nums[read] if it is not x
        (void)x;  // delete this line
    }
    return write;
}
