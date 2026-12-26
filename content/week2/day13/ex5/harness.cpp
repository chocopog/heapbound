#include "solution.cpp"
#include "harness.h"

int main() {
    auto names = read<std::vector<std::string>>();
    auto scores = read<std::vector<int>>();
    print(podium(names, scores));
}
