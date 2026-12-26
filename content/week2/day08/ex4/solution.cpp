#include <vector>
using namespace std;

vector<int> interleave(const vector<int>& a, const vector<int>& b) {
    vector<int> result;
    for (size_t i = 0; i < a.size(); i++) {
        result.push_back(a[i]);
        result.push_back(b[i]);
    }
    return result;
}
