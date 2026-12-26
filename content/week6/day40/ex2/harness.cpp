#include "solution.cpp"
#include "harness.h"

int main() {
    auto pages = read<std::vector<int>>();
    auto days = read<int>();
    print(lowestSpeed(pages, days));
}
