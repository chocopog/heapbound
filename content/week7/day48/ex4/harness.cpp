#include "solution.cpp"
#include "harness.h"

int main() {
    auto votes = read<std::vector<int>>();
    print(majority(votes));
}
