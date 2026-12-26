#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v = {1, 3, 7, 11};
    int left = 0, right = 3;
    while (left < right) {
        int sum = v[left] + v[right];
        cout << v[left] << "+" << v[right] << "\n";
        if (sum == 10) break;
        if (sum < 10) left++;
        else right--;
    }
    cout << left << right << "\n";
    return 0;
}
