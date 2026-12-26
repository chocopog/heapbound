#include <algorithm>
using namespace std;

class Range {
public:
    Range(int a, int b) : low(min(a, b)), high(max(a, b)) {}
    int length() const { return high - low + 1; }
    bool contains(int x) const { return low <= x && x <= high; }
    bool overlaps(const Range& other) const { return low <= other.high && other.low <= high; }

private:
    int low;
    int high;
};
