#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {4, 9, 2, 7};
    auto it = find(v.begin(), v.end(), 2);
    cout << it - v.begin() << "\n";
    ++it;
    cout << *it << "\n";
    reverse(v.begin() + 1, v.end());
    for (int x : v) cout << x << " ";
    cout << "\n" << *max_element(v.begin(), v.end()) << "\n";
    return 0;
}
