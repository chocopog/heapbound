#include "solution.cpp"
#include "harness.h"

// Input: the ends of the first range, the ends of the second, and x.
int main() {
    int a = 0, b = 0, c = 0, d = 0, x = 0;
    std::cin >> a >> b >> c >> d >> x;
    const Range first(a, b), second(c, d);
    print(first.length());
    print(first.contains(x));
    print(first.overlaps(second));
}
