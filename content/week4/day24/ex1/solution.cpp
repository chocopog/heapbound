#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {3, 1, 3, 4, 1};
    unordered_set<int> s(v.begin(), v.end());
    cout << v.size() << " " << s.size() << "\n";
    s.insert(1);
    s.erase(3);
    cout << s.size() << " " << s.count(3) << " " << s.count(1) << "\n";
    cout << s.insert(4).second << s.insert(9).second << "\n";
    return 0;
}
