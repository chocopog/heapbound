#include <algorithm>
#include <vector>
using namespace std;

int bestProfit(const vector<int>& prices) {
    int lowest = prices.empty() ? 0 : prices[0], best = 0;
    for (int price : prices) {
        lowest = min(lowest, price);
        best = max(best, price - lowest);
    }
    return best;
}
