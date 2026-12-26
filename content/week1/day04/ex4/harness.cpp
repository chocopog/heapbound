#include "solution.cpp"
#include "harness.h"

int main() {
    auto value = read<int>();
    auto low = read<int>();
    auto high = read<int>();
    clamp(value, low, high);
    print(value);
}
