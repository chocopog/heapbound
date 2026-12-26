#include "solution.cpp"
#include "harness.h"

// Prints the index that the returned pointer stands for, or "nullptr".
int main() {
    auto nums = read<std::vector<int>>();
    int target = read<int>();
    const int* begin = nums.data();
    const int* found = locate(begin, begin + nums.size(), target);
    if (found == nullptr) std::cout << "nullptr\n";
    else std::cout << "index " << found - begin << "\n";
}
