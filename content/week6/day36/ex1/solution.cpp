#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {5, 2, 3, 4};
    vector<int> prefix = {0};
    for (int x : v) prefix.push_back(prefix.back() + x);
    cout << prefix.size() << " " << prefix[2] << "\n";
    cout << prefix[3] - prefix[1] << "\n";
    cout << prefix[4] - prefix[0] << "\n";
    return 0;
}
