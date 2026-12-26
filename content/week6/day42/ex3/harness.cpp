#include "solution.cpp"
#include "harness.h"

int main() {
    auto bed = read<std::vector<int>>();
    auto n = read<int>();
    print(canPlant(bed, n));
}
