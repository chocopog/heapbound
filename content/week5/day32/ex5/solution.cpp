#include <algorithm>
#include <vector>
using namespace std;

int happy(vector<int> wishes, vector<int> cookies) {
    sort(wishes.begin(), wishes.end());
    sort(cookies.begin(), cookies.end());
    size_t child = 0;
    for (int cookie : cookies) {
        if (child < wishes.size() && cookie >= wishes[child]) child++;
    }
    return child;
}
