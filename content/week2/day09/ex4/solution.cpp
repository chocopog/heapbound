#include <vector>
using namespace std;

vector<int> columnSums(const vector<vector<int>>& grid) {
    vector<int> sums(grid[0].size(), 0);
    for (const vector<int>& row : grid) {
        for (size_t c = 0; c < row.size(); c++) sums[c] += row[c];
    }
    return sums;
}
