#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

int newVisitors(const vector<string>& yesterday, const vector<string>& today) {
    unordered_set<string> seen(yesterday.begin(), yesterday.end());
    int fresh = 0;
    for (const string& name : today) {
        if (seen.insert(name).second) fresh++;
    }
    return fresh;
}
