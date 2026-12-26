#include <unordered_set>
#include <vector>
using namespace std;

vector<int> sharedAll(const vector<int>& a, const vector<int>& b) {
    unordered_set<int> have(a.begin(), a.end());
    vector<int> result;
    for (int x : b) {
        if (have.count(x)) {
            result.push_back(x);
            have.erase(x);
        }
    }
    return result;
}
