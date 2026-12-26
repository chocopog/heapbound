#include <iostream>
using namespace std;

int main() {
    int i = 0, j = 5;
    while (i < j) {
        cout << i << " " << j << "\n";
        i += 2;
        j--;
    }
    cout << "end " << i + j << "\n";
    return 0;
}
