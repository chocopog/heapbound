#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    auto asks = read<std::vector<std::vector<int>>>();
    print(answer(nums, asks));
}
