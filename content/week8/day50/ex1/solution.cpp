#include <algorithm>
#include <vector>
using namespace std;

int bestDays(const vector<int>& pay, int days) {
    int sum = 0;
    for (int i = 0; i < days; i++) sum += pay[i];
    int best = sum;
    for (int i = days; i < (int)pay.size(); i++) {
        sum += pay[i] - pay[i - days];
        best = max(best, sum);
    }
    return best;
}
