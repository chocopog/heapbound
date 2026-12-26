#include <iostream>
using namespace std;

int up(int a, int b) { return (a + b - 1) / b; }

int main() {
    cout << 7 / 3 << " " << up(7, 3) << "\n";
    cout << up(6, 3) << " " << up(1, 3) << " " << up(0, 3) << "\n";
    int total = 0;
    for (int p : {7, 6, 1}) total += up(p, 3);
    cout << total << "\n";
    return 0;
}
