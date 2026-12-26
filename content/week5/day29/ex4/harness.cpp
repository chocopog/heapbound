#include "solution.cpp"
#include "harness.h"

int main() {
    auto pages = read<std::vector<int>>();
    auto limit = read<int>();
    print(printOrder(pages, limit));
}
