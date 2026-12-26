#include "solution.cpp"
#include "harness.h"

int main() {
    auto walls = read<std::vector<int>>();
    print(mostWater(walls));
}
