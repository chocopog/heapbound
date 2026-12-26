#include "solution.cpp"
#include "harness.h"

int main() {
    auto prices = read<std::vector<int>>();
    print(bestProfit(prices));
}
