#include "solution.cpp"
#include "harness.h"

int main() {
    int a = read<int>(), b = read<int>(), c = read<int>();
    int smallest = 12345, largest = -12345;
    minMax(a, b, c, smallest, largest);
    std::cout << smallest << " " << largest << "\n";
}
