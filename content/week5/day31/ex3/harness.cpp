#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    int x = read<int>();
    int count = removeValue(nums, x);
    nums.resize(count);
    print(nums);
}
