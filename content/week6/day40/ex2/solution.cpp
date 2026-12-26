#include <algorithm>
#include <vector>
using namespace std;

int daysNeeded(const vector<int>& pages, int speed) {
    int days = 0;
    for (int p : pages) days += (p + speed - 1) / speed;
    return days;
}

int lowestSpeed(const vector<int>& pages, int days) {
    int low = 1, high = *max_element(pages.begin(), pages.end());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (daysNeeded(pages, mid) <= days) high = mid;
        else low = mid + 1;
    }
    return low;
}
