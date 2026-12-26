#include "solution.cpp"
#include "harness.h"

int main() {
    auto actions = read<std::vector<std::string>>();
    print(remaining(actions));
}
