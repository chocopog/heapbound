#include <unordered_map>
#include <vector>
using namespace std;

vector<int> twoPrices(const vector<int>& prices, int budget) {
    unordered_map<int, int> where;
    for (int i = 0; i < (int)prices.size(); i++) {
        int need = budget - prices[i];
        if (where.count(need)) return {where[need], i};
        where[prices[i]] = i;
    }
    return {};
}
