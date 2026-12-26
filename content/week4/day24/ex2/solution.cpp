#include <unordered_set>
#include <vector>
using namespace std;

vector<int> common(const vector<int>& a, const vector<int>& b) {
    unordered_set<int> inA(a.begin(), a.end());
    vector<int> result;
    for (int x : b) {
        if (inA.count(x)) {
            result.push_back(x);
            inA.erase(x);
        }
    }
    return result;
}
