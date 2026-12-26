#include <algorithm>
#include <vector>
using namespace std;

int indexOf(const vector<int>& v, int x) {
    auto it = find(v.begin(), v.end(), x);
    if (it == v.end()) return -1;
    return it - v.begin();
}
