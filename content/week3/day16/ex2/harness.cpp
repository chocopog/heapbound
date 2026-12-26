#include "solution.cpp"
#include "harness.h"

int main() {
    int width = read<int>(), length = read<int>();
    const Garden garden(width, length);
    print(garden.area());
    print(garden.fence());
}
