#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    int* found = largest(nums);
    if (found == nullptr) {
        std::cout << "nullptr\n";
    } else {
        *found = 0;
        print(nums);
    }
}
