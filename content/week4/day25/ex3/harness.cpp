#include "solution.cpp"
#include "harness.h"

int main() {
    auto guests = read<std::vector<std::string>>();
    auto table = read<std::vector<int>>();
    auto t = read<int>();
    print(atTable(guests, table, t));
}
