#include <vector>
using namespace std;

void removeAll(vector<int>& v, int x) {
    for (auto it = v.begin(); it != v.end(); ++it) {
        if (*it == x) v.erase(it);
    }
}
