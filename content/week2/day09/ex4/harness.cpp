#include "solution.cpp"
#include "harness.h"

int main() {
    auto grid = read<std::vector<std::vector<int>>>();
    print(columnSums(grid));
}
