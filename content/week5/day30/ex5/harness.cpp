#include "solution.cpp"
#include "harness.h"

int main() {
    auto weights = read<std::vector<int>>();
    auto limit = read<int>();
    print(boats(weights, limit));
}
