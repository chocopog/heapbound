#include "solution.cpp"
#include "harness.h"

int main() {
    int a = read<int>(), b = read<int>();
    exchange(&a, &b);
    std::cout << a << " " << b << "\n";
}
