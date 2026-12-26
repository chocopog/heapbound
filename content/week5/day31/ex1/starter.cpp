#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {5, 2, 7, 4, 9};
    int write = 0;
    for (int x : v) {
        if (x > 4) v[write++] = x;
    }
    cout << write << "\n";
    for (int x : v) cout << x << " ";
    cout << "\n";
    return 0;
}
