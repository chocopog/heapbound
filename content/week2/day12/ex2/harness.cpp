#include "solution.cpp"
#include "harness.h"

int main() {
    auto v = read<std::vector<int>>();
    auto x = read<int>();
    removeAll(v, x);
    print(v);
}
