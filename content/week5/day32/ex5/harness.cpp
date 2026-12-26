#include "solution.cpp"
#include "harness.h"

int main() {
    auto wishes = read<std::vector<int>>();
    auto cookies = read<std::vector<int>>();
    print(happy(wishes, cookies));
}
