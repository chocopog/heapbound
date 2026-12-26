#include "solution.cpp"
#include "harness.h"

int main() {
    auto base = read<int>();
    auto exponent = read<int>();
    print(power(base, exponent));
}
