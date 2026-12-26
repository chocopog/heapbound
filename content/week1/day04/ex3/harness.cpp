#include "solution.cpp"
#include "harness.h"

int main() {
    int a = read<int>(), b = read<int>();
    int quotient = -1, rest = -1;
    divide(a, b, quotient, rest);
    std::cout << quotient << " " << rest << "\n";
}
