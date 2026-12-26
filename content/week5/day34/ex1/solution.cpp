#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {2, 3, 4, 1};
    int left = 0, sum = 0;
    for (int right = 0; right < 4; right++) {
        sum += v[right];
        while (sum > 5) sum -= v[left++];
        cout << left << "-" << right << " size " << right - left + 1 << "\n";
    }
    return 0;
}
