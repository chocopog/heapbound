#include <vector>
using namespace std;

int diagonal(const vector<vector<int>>& grid) {
    int sum = 0;
    int n = grid.size();
    for (int i = 0; i < n; i++) {
        sum += grid[i][i];
    }
    return sum;
}
