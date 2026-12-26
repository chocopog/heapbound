#include <algorithm>
#include <stack>
#include <utility>
using namespace std;

class MaxStack {
public:
    void push(int x) {
        int best = items.empty() ? x : max(x, items.top().second);
        items.push({x, best});
    }
    void pop() { items.pop(); }
    int top() { return items.top().first; }
    int largest() { return items.top().second; }

private:
    stack<pair<int, int>> items;  // value, largest up to here
};
