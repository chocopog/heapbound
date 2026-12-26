#include "harness.h"

int firstBad = 0;
int calls = 0;
bool broken(int version) {
    calls++;
    return version >= firstBad;
}

#include "solution.cpp"

int main() {
    int n = read<int>();
    firstBad = read<int>();
    print(firstBroken(n));
    if (calls > 40) std::cout << "too many calls of broken(): " << calls << "\n";
}
