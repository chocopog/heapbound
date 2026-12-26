#include "solution.cpp"
#include "harness.h"

void show(const Shape& shape) { std::cout << shape.area() << " " << shape.perimeter() << "\n"; }

// Input: width and height of a rectangle, then the side of a square.
int main() {
    int w = 0, h = 0, s = 0;
    std::cin >> w >> h >> s;
    show(Rectangle(w, h));
    show(Square(s));
}
