#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    print(isMirrored(nums.data(), (int)nums.size()));
}
