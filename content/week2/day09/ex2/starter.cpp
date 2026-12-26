#include <vector>
using namespace std;

int richest(const vector<vector<int>>& grid) {
    int best = 0;
    int sum = 0;
    for (const vector<int>& row : grid) {
        for (int x : row) sum += x;
        if (sum > best) best = sum;
    }
    return best;
}
