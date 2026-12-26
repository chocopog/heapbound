#include "solution.cpp"
#include "harness.h"

int main() {
    int a = read<int>(), b = read<int>(), c = read<int>();
    rotate3(a, b, c);
    std::cout << a << " " << b << " " << c << "\n";
}
