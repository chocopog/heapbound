#include "solution.cpp"
#include "harness.h"

int main() {
    auto pay = read<std::vector<int>>();
    auto days = read<int>();
    print(bestDays(pay, days));
}
