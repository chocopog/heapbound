#include <iostream>
using namespace std;

void walk(int n) {
    if (n == 0) {
        cout << "* ";
        return;
    }
    cout << n << " ";
    walk(n - 1);
    cout << n << " ";
}

int main() {
    walk(3);
    cout << "\n";
    return 0;
}
