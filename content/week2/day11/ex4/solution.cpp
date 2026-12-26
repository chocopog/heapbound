#include <utility>
#include <vector>
using namespace std;

pair<int, int> highestPoint(const vector<int>& steps) {
    pair<int, int> best = {0, 0};
    int height = 0;
    for (int i = 0; i < (int)steps.size(); i++) {
        height += steps[i];
        if (height > best.first) best = {height, i + 1};
    }
    return best;
}
