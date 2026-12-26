#include "solution.cpp"
#include "harness.h"

int main() {
    auto fruits = read<std::vector<int>>();
    print(twoBaskets(fruits));
}
