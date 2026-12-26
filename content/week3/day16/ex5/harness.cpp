#include "solution.cpp"
#include "harness.h"

void show(const Fraction& f) { std::cout << f.top() << "/" << f.bottom() << "\n"; }

// Input: top and bottom of two fractions. Prints a, b, a + b and a * b.
int main() {
    int t = 0, b = 1;
    std::cin >> t >> b;
    const Fraction first(t, b);
    std::cin >> t >> b;
    const Fraction second(t, b);
    show(first);
    show(second);
    show(first + second);
    show(first * second);
}
