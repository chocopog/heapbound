#include "solution.cpp"
#include "harness.h"

int main() {
    auto text = read<std::string>();
    auto part = read<std::string>();
    print(contains(text, part));
}
