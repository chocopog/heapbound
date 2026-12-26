#include "solution.cpp"
#include "harness.h"

int main() {
    auto yesterday = read<std::vector<std::string>>();
    auto today = read<std::vector<std::string>>();
    print(newVisitors(yesterday, today));
}
