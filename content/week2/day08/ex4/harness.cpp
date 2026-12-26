#include "solution.cpp"
#include "harness.h"

int main() {
    auto a = read<std::vector<int>>();
    auto b = read<std::vector<int>>();
    print(interleave(a, b));
}
