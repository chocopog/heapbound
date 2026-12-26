#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

int daysFor(const vector<int>& boxes, int capacity) {
    int days = 1, load = 0;
    for (int box : boxes) {
        if (load + box > capacity) {
            days++;
            load = 0;
        }
        load += box;
    }
    return days;
}

int smallestShip(const vector<int>& boxes, int days) {
    int low = *max_element(boxes.begin(), boxes.end());
    int high = accumulate(boxes.begin(), boxes.end(), 0);
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (daysFor(boxes, mid) <= days) high = mid;
        else low = mid + 1;
    }
    return low;
}
