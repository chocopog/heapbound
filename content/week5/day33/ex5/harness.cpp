#include "solution.cpp"
#include "harness.h"

int main() {
    auto word = read<std::string>();
    auto text = read<std::string>();
    print(shuffledInside(word, text));
}
