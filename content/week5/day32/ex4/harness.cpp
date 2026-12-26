#include "solution.cpp"
#include "harness.h"

int main() {
    auto a = read<std::vector<int>>();
    int n = read<int>();
    auto b = read<std::vector<int>>();
    mergeInto(a, n, b);
    print(a);
}
