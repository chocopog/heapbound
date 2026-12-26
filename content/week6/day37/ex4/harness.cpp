#include "solution.cpp"
#include "harness.h"

int main() {
    auto bits = read<std::vector<int>>();
    print(balancedStretch(bits));
}
