#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {2, -2, 2};
    int k = 0, now = 0, count = 0;
    unordered_map<int, int> seen;
    seen[0] = 1;
    for (int x : v) {
        now += x;
        count += seen[now - k];
        seen[now]++;
        cout << now << ":" << count << " ";
    }
    cout << "\n";
    return 0;
}
