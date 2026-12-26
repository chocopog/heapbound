#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    auto limit = read<int>();
    print(smallestDivisor(nums, limit));
}
