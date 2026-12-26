#include <vector>
using namespace std;

void removeAll(vector<int>& v, int x) {
    auto it = v.begin();
    while (it != v.end()) {
        if (*it == x) it = v.erase(it);
        else ++it;
    }
}
