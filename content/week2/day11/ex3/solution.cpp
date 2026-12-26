#include <utility>
#include <vector>
using namespace std;

pair<int, int> positiveStats(const vector<int>& nums) {
    pair<int, int> result = {0, 0};
    for (int x : nums) {
        if (x > 0) {
            result.first += x;
            result.second++;
        }
    }
    return result;
}
