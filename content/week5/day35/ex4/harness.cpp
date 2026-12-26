#include "solution.cpp"
#include "harness.h"

int main() {
    auto s = read<std::string>();
    auto k = read<int>();
    print(sameAfterChanges(s, k));
}
