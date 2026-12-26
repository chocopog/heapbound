#include "solution.cpp"
#include "harness.h"

int main() {
    auto s = read<std::string>();
    print(mirror(s, 0, static_cast<int>(s.size()) - 1));
}
