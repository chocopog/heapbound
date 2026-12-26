#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int last = n % 10;
    int rest = n / 10;
    cout << last << "\n" << rest << "\n";
    return 0;
}
