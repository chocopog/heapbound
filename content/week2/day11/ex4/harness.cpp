#include "solution.cpp"
#include "harness.h"

int main() {
    auto steps = read<std::vector<int>>();
    print(highestPoint(steps));
}
