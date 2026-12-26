#include "solution.cpp"
#include "harness.h"

int main() {
    auto names = read<std::vector<std::string>>();
    auto amounts = read<std::vector<int>>();
    print(topSeller(names, amounts));
}
