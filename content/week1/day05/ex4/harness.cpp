#include "solution.cpp"
#include "harness.h"

int main() {
    auto a = read<std::vector<int>>();
    print(aboveAverage(a.data(), static_cast<int>(a.size())));
}
