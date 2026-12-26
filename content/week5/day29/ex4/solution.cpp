#include <queue>
#include <utility>
#include <vector>
using namespace std;

vector<int> printOrder(const vector<int>& pages, int limit) {
    queue<pair<int, int>> jobs;
    for (int i = 0; i < (int)pages.size(); i++) jobs.push({i, pages[i]});
    vector<int> finished;
    while (!jobs.empty()) {
        auto [job, left] = jobs.front();
        jobs.pop();
        left -= limit;
        if (left > 0) jobs.push({job, left});
        else finished.push_back(job);
    }
    return finished;
}
