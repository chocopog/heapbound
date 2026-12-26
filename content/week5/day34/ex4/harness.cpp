#include "solution.cpp"
#include "harness.h"

int main() {
    auto bits = read<std::vector<int>>();
    auto k = read<int>();
    print(longestOnes(bits, k));
}
