#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {2, 4, 4, 4, 7};
    auto a = lower_bound(v.begin(), v.end(), 4);
    auto b = upper_bound(v.begin(), v.end(), 4);
    cout << a - v.begin() << " " << b - v.begin() << " " << b - a << "\n";
    cout << *lower_bound(v.begin(), v.end(), 5) << "\n";
    cout << (lower_bound(v.begin(), v.end(), 9) == v.end()) << "\n";
    return 0;
}
