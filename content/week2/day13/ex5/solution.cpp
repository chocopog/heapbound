#include <algorithm>
#include <string>
#include <utility>
#include <vector>
using namespace std;

vector<string> podium(const vector<string>& names, const vector<int>& scores) {
    vector<pair<int, string>> players;
    for (size_t i = 0; i < names.size(); i++) players.push_back({scores[i], names[i]});
    sort(players.begin(), players.end(), [](const auto& a, const auto& b) {
        if (a.first != b.first) return a.first > b.first;
        return a.second < b.second;
    });
    vector<string> result;
    for (const auto& player : players) result.push_back(player.second);
    return result;
}
