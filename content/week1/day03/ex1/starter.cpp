#include <iostream>
using namespace std;

int bump(int n) {
    n = n + 10;
    return n * 2;
}

int main() {
    int x = 1;
    bump(x);
    cout << x << "\n";
    int y = bump(x);
    cout << x << " " << y << "\n";
    cout << bump(bump(0)) << "\n";
    return 0;
}
