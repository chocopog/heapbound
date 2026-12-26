#include <vector>
using namespace std;

vector<int> runningTotal(const vector<int>& nums) {
    vector<int> result;
    int total = 0;
    for (int x : nums) {
        total += x;
        result.push_back(total);
    }
    return result;
}
