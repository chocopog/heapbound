#include "solution.cpp"
#include "harness.h"

int main() {
    auto boxes = read<std::vector<int>>();
    auto days = read<int>();
    print(smallestShip(boxes, days));
}
