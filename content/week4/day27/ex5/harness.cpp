#include "solution.cpp"
#include "harness.h"

int main() {
    auto heights = read<std::vector<int>>();
    print(seaView(heights));
}
