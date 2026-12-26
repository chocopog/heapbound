#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {4, 2, 3, 6, 1};
    int k = 3, sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += v[i];
        if (i >= k) sum -= v[i - k];
        if (i >= k - 1) cout << sum << " ";
    }
    cout << "\n";
    return 0;
}
