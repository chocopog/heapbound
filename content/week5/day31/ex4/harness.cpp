#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    int count = atMostTwice(nums);
    nums.resize(count);
    print(nums);
}
