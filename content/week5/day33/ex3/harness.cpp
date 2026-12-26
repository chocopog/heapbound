#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    auto k = read<int>();
    auto limit = read<int>();
    print(goodStretches(nums, k, limit));
}
