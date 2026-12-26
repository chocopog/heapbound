#include <unordered_map>
#include <vector>
using namespace std;

vector<int> sharedAll(const vector<int>& a, const vector<int>& b) {
    unordered_map<int, int> have;
    for (int x : a) have[x]++;
    vector<int> result;
    for (int x : b) {
        if (have[x] > 0) {
            result.push_back(x);
            have[x]--;
        }
    }
    return result;
}
