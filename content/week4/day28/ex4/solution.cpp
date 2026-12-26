#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using namespace std;

vector<string> topThree(const vector<string>& words) {
    unordered_map<string, int> count;
    for (const string& word : words) count[word]++;
    vector<pair<string, int>> items(count.begin(), count.end());
    sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });
    vector<string> result;
    for (size_t i = 0; i < items.size() && i < 3; i++) result.push_back(items[i].first);
    return result;
}
