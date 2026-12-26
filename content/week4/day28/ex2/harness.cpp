#include "solution.cpp"
#include "harness.h"

int main() {
    auto a = read<std::string>();
    auto b = read<std::string>();
    print(sameAfterTyping(a, b));
}
