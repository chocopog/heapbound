#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

vector<vector<string>> families(const vector<string>& words) {
    unordered_map<string, int> row;
    vector<vector<string>> result;
    for (const string& word : words) {
        string key = word;
        sort(key.begin(), key.end());
        if (!row.count(key)) {
            row[key] = result.size();
            result.push_back({});
        }
        result[row[key]].push_back(word);
    }
    return result;
}
