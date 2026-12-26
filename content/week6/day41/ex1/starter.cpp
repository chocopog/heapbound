#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {1, 0, 1, 0, 1};
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < 5; right++) {
        zeros += v[right] == 0;
        while (zeros > 1) zeros -= v[left++] == 0;
        best = max(best, right - left + 1);
        cout << left;
    }
    cout << "\n" << best << "\n";
    return 0;
}
