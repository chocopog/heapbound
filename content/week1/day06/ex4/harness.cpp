#include "solution.cpp"
#include "harness.h"

int main() {
    auto s = read<std::string>();
    auto letter = read<char>();
    print(removeLetter(s, letter));
}
