#include <utility>
#include <vector>
using namespace std;

void evensFirst(vector<int>& nums) {
    int write = 0;
    for (int read = 0; read < (int)nums.size(); read++) {
        if (nums[read] % 2 == 0) {
            swap(nums[write], nums[read]);
            write++;
        }
    }
}
