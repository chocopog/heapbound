#include "solution.cpp"
#include "harness.h"

int main() {
    auto tokens = read<std::vector<std::string>>();
    print(calculate(tokens));
}
