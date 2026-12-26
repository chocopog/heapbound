#include <vector>
using namespace std;

int removeValue(vector<int>& nums, int x) {
    int write = 0;
    for (int read = 0; read < (int)nums.size(); read++) {
        if (nums[read] != x) nums[write++] = nums[read];
    }
    return write;
}
