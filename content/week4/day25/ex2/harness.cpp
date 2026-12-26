#include "solution.cpp"
#include "harness.h"

int main() {
    auto words = read<std::vector<std::string>>();
    print(groupCount(words));
}
