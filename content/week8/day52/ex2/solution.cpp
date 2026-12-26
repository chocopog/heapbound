#include <algorithm>
#include <vector>
using namespace std;

int shortestPlan(const vector<int>& minutes, int goal) {
    int left = 0, sum = 0, best = -1;
    for (int right = 0; right < (int)minutes.size(); right++) {
        sum += minutes[right];
        while (sum >= goal) {
            int days = right - left + 1;
            if (best == -1 || days < best) best = days;
            sum -= minutes[left++];
        }
    }
    return best;
}
