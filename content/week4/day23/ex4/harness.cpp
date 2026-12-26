#include "solution.cpp"
#include "harness.h"

int main() {
    auto prices = read<std::vector<int>>();
    auto budget = read<int>();
    print(twoPrices(prices, budget));
}
