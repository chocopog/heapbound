#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {5};
    v.push_back(6);
    v.push_back(7);
    cout << v.size() << " " << v.back() << "\n";
    v.pop_back();
    v[0] = v.back();
    for (int x : v) cout << x << " ";
    cout << "\n";
    vector<int> z(3, 1);
    cout << z.size() + v.size() << "\n";
    return 0;
}
