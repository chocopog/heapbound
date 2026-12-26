#include "solution.cpp"
#include "harness.h"

int main() {
    auto students = read<std::vector<int>>();
    auto pile = read<std::vector<int>>();
    print(hungry(students, pile));
}
