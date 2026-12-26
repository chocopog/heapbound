#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();
    print(closestNeighbours(nums));
}
