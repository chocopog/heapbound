#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    auto x = read<int>();
    print(howMany(nums, x));
}
