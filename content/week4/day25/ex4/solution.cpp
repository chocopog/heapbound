#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

string topSeller(const vector<string>& names, const vector<int>& amounts) {
    unordered_map<string, int> total;
    for (size_t i = 0; i < names.size(); i++) total[names[i]] += amounts[i];
    string best = names[0];
    for (auto& [name, sum] : total) {
        if (sum > total.at(best) || (sum == total.at(best) && name < best)) best = name;
    }
    return best;
}
