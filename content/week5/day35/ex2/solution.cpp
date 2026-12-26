#include <algorithm>
#include <vector>
using namespace std;

int mostWater(const vector<int>& walls) {
    int left = 0, right = (int)walls.size() - 1, best = 0;
    while (left < right) {
        best = max(best, min(walls[left], walls[right]) * (right - left));
        if (walls[left] < walls[right]) left++;
        else right--;
    }
    return best;
}
