#include "solution.cpp"
#include "harness.h"

int main() {
    auto digits = read<std::vector<int>>();
    print(addOne(digits));
}
