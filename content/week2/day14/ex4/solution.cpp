#include <algorithm>
#include <vector>
using namespace std;

vector<vector<int>> joinMeetings(vector<vector<int>> meetings) {
    sort(meetings.begin(), meetings.end());
    vector<vector<int>> result;
    for (const vector<int>& m : meetings) {
        if (!result.empty() && m[0] <= result.back()[1]) {
            result.back()[1] = max(result.back()[1], m[1]);
        } else {
            result.push_back(m);
        }
    }
    return result;
}
