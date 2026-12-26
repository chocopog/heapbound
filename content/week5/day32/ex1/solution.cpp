#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a = {1, 4, 6, 9}, b = {2, 4, 9};
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] == b[j]) {
            cout << "=" << a[i] << " ";
            i++;
            j++;
        } else if (a[i] < b[j]) {
            cout << "a" << a[i++] << " ";
        } else {
            cout << "b" << b[j++] << " ";
        }
    }
    cout << "\n" << i << j << "\n";
    return 0;
}
