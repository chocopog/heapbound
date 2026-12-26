#include <iostream>
using namespace std;

int main() {
    int a[4] = {10, 20, 30, 40};
    for (int i = 0; i + 1 < 4; i++) {
        a[i] = a[i + 1];
    }
    for (int i = 0; i < 4; i++) cout << a[i] << " ";
    cout << "\n" << a[a[0] / 10] << "\n";
    return 0;
}
