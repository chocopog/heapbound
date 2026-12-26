#include "solution.cpp"
#include "harness.h"

int main() {
    auto a = read<std::vector<int>>();
    print(secondLargest(a.data(), static_cast<int>(a.size())));
}
