#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    int count = -1;
    int* result = evens(nums.data(), (int)nums.size(), count);
    std::cout << "count " << count << "\n";
    if (result == nullptr) std::cout << "nullptr\n";
    else print(std::vector<int>(result, result + count));
    delete[] result;
}
