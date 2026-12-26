#include <iostream>
#include <map>
#include <vector>
using namespace std;

int main() {
    map<int, vector<int>> box;
    for (int x : {5, 4, 9, 7, 6}) box[x % 3].push_back(x);
    for (auto& [key, items] : box) {
        cout << key << ":";
        for (int x : items) cout << " " << x;
        cout << "\n";
    }
    return 0;
}
