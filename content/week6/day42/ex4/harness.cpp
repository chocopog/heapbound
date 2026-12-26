#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    auto k = read<int>();
    print(longestWithSum(nums, k));
}
