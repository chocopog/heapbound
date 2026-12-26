#include <algorithm>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

int groupCount(const vector<string>& words) {
    unordered_set<string> keys;
    for (const string& word : words) {
        string key = word;
        sort(key.begin(), key.end());
        keys.insert(key);
    }
    return keys.size();
}
