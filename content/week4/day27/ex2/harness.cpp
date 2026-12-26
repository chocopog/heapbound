#include "solution.cpp"
#include "harness.h"

int main() {
    auto temps = read<std::vector<int>>();
    print(daysUntilWarmer(temps));
}
