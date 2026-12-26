#include <queue>
#include <vector>
using namespace std;

vector<int> recent(const vector<int>& times) {
    queue<int> q;
    vector<int> result;
    for (int t : times) {
        q.push(t);
        while (q.front() < t - 10) q.pop();
        result.push_back(q.size());
    }
    return result;
}
