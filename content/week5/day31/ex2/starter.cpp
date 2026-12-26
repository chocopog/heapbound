#include <vector>
using namespace std;

int uniqueValues(vector<int>& nums) {
    int write = 0;
    for (int read = 1; read < (int)nums.size(); read++) {
        if (nums[read] != nums[write]) {
            nums[write] = nums[read];
            write++;
        }
    }
    return write;
}
