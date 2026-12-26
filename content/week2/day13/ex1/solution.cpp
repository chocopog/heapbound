#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {12, 5, 30, 21};
    sort(v.begin(), v.end());
    cout << v[0] << " " << v[3] << "\n";
    sort(v.begin(), v.end(), [](int a, int b) { return a % 10 < b % 10; });
    for (int x : v) cout << x << " ";
    cout << "\n";
    int steps = 0;
    for (int i = 0; i < 4; i++)
        for (int j = i + 1; j < 4; j++) steps++;
    cout << steps << "\n";
    return 0;
}
