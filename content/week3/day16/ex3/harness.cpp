#include "solution.cpp"
#include "harness.h"

int main() {
    const Duration d(read<int>());
    std::cout << d.hours() << " " << d.rest() << "\n";
}
