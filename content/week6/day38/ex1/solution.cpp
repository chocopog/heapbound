#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {1, 4, 7, 9, 12, 15, 20};
    int low = 0, high = 6;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        cout << low << "-" << high << " mid " << mid << "\n";
        if (v[mid] == 12) break;
        if (v[mid] < 12) low = mid + 1;
        else high = mid - 1;
    }
    return 0;
}
