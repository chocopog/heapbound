#include <algorithm>
#include "solution.cpp"
#include "harness.h"

// Prints the even part as it is, and the odd part sorted, because its order is free.
int main() {
    auto nums = read<std::vector<int>>();
    evensFirst(nums);
    auto odd = nums.begin();
    while (odd != nums.end() && *odd % 2 == 0) ++odd;
    std::sort(odd, nums.end());
    print(nums);
}
