#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    auto target = read<int>();
    print(insertPosition(nums, target));
}
