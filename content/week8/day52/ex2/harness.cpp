#include "solution.cpp"
#include "harness.h"

int main() {
    auto minutes = read<std::vector<int>>();
    auto goal = read<int>();
    print(shortestPlan(minutes, goal));
}
