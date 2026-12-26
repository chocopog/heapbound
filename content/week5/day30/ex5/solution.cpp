#include <algorithm>
#include <vector>
using namespace std;

int boats(vector<int> weights, int limit) {
    sort(weights.begin(), weights.end());
    int left = 0, right = (int)weights.size() - 1, count = 0;
    while (left <= right) {
        if (weights[left] + weights[right] <= limit) left++;
        right--;
        count++;
    }
    return count;
}
