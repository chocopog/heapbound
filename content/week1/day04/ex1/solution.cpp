#include <iostream>
using namespace std;

void change(int a, int& b) {
    a = 10;
    b = 20;
    cout << a << "\n";
}

int main() {
    int x = 1, y = 2;
    change(x, y);
    cout << x << " " << y << "\n";
    int& r = x;
    r = 7;
    y = r;
    r = 8;
    cout << x << " " << y << "\n";
    return 0;
}
