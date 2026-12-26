#include <iostream>
#include <utility>
using namespace std;

int main() {
    pair<int, int> a = {3, 5}, b = {3, 7}, c = {4, 0};
    cout << (a < b) << (c < b) << "\n";
    auto [x, y] = a;
    x = 100;
    cout << a.first << " " << x + y << "\n";
    a.second += c.first;
    cout << a.second << "\n";
    return 0;
}
