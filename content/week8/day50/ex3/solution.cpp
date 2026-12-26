#include <algorithm>
#include <functional>
#include <string>
#include <utility>
#include <vector>
using namespace std;

vector<string> ranks(const vector<int>& scores) {
    vector<pair<int, int>> order;
    for (int i = 0; i < (int)scores.size(); i++) order.push_back({scores[i], i});
    sort(order.begin(), order.end(), greater<>());
    vector<string> medals = {"gold", "silver", "bronze"};
    vector<string> result(scores.size());
    for (size_t place = 0; place < order.size(); place++) {
        result[order[place].second] = place < 3 ? medals[place] : to_string(place + 1);
    }
    return result;
}
