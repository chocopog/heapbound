#include "solution.cpp"
#include "harness.h"

int main() {
    auto tiles = read<std::string>();
    auto k = read<int>();
    print(paint(tiles, k));
}
