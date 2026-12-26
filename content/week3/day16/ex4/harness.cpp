#include "solution.cpp"
#include "harness.h"

// Input: hours, minutes and minutes to add, for two clocks.
int main() {
    int h = 0, m = 0, plus = 0;
    std::cin >> h >> m >> plus;
    Clock a(h, m);
    a.add(plus);
    std::cin >> h >> m >> plus;
    Clock b(h, m);
    b.add(plus);
    const Clock& first = a;
    const Clock& second = b;
    print(first.text());
    print(second.text());
    print(first == second);
}
