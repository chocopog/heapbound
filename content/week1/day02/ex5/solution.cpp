#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int steps = 0;
    while (n > 1) {
        if (n % 2 == 0) n /= 2;
        else n--;
        steps++;
    }
    cout << steps << "\n";
    return 0;
}
