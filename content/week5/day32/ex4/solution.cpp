#include <vector>
using namespace std;

void mergeInto(vector<int>& a, int n, const vector<int>& b) {
    int i = n - 1, j = (int)b.size() - 1;
    int place = (int)a.size() - 1;
    while (j >= 0) {
        if (i >= 0 && a[i] > b[j]) a[place--] = a[i--];
        else a[place--] = b[j--];
    }
}
