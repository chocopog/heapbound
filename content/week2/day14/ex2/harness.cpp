#include "solution.cpp"
#include "harness.h"

int main() {
    auto text = read<std::string>();
    print(reverseWords(text));
}
