#include "solution.cpp"
#include "harness.h"

int main() {
    auto scores = read<std::vector<int>>();
    print(ranks(scores));
}
