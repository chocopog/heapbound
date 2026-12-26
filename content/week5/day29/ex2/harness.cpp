#include "solution.cpp"
#include "harness.h"

int main() {
    auto times = read<std::vector<int>>();
    print(recent(times));
}
