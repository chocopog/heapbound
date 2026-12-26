#include <algorithm>
#include <unordered_map>
#include <vector>
using namespace std;

int balancedStretch(const vector<int>& bits) {
    unordered_map<int, int> first;
    first[0] = -1;
    int now = 0, best = 0;
    for (int i = 0; i < (int)bits.size(); i++) {
        now += bits[i] == 1 ? 1 : -1;
        if (first.count(now)) best = max(best, i - first[now]);
        else first[now] = i;
    }
    return best;
}
