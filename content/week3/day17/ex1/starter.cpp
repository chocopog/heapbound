#include <iostream>
using namespace std;

int main() {
    int x = 1, y = 2;
    int* p = &x;
    int* q = p;
    *p = 7;
    cout << x << " " << *q << "\n";
    p = &y;
    *p += 1;
    cout << x << " " << y << "\n";
    *q = *p;
    cout << x << " " << y << " " << (p == q ? "same" : "different") << "\n";
    return 0;
}
