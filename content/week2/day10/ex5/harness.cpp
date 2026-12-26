#include "solution.cpp"
#include "harness.h"

int main() {
    auto word = read<std::string>();
    print(shorten(word));
}
