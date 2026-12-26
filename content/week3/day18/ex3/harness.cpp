#include "solution.cpp"
#include "harness.h"

// Changes the original afterwards: a real copy must not notice.
int main() {
    auto nums = read<std::vector<int>>();
    int n = (int)nums.size();
    int* copy = cloneArray(nums.data(), n);
    if (copy == nullptr) {
        std::cout << "nullptr\n";
        return 0;
    }
    for (int& x : nums) x = -1;
    print(std::vector<int>(copy, copy + n));
    delete[] copy;
}
