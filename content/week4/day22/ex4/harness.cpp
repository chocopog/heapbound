#include "solution.cpp"
#include "harness.h"

int main() {
    auto word = read<std::string>();
    auto letters = read<std::string>();
    print(canBuild(word, letters));
}
