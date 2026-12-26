#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<vector<int>> g = {{1, 2, 3}, {4, 5, 6}};
    cout << g[0][2] << " " << g[1][0] << "\n";
    int sum = 0;
    for (size_t r = 0; r < g.size(); r++) sum += g[r][2];
    cout << sum << "\n";
    g[0].push_back(9);
    cout << g.size() << " " << g[0].size() << " " << g[1].size() << "\n";
    return 0;
}
