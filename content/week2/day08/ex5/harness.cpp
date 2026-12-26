#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    rotateOne(nums);
    print(nums);
}
