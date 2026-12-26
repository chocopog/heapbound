#include <stack>
using namespace std;

class MyQueue {
public:
    void push(int x) { in.push(x); }
    int pop() {
        refill();
        int x = out.top();
        out.pop();
        return x;
    }
    int front() {
        refill();
        return out.top();
    }
    bool empty() { return in.empty() && out.empty(); }

private:
    stack<int> in, out;
    void refill() {
        if (!out.empty()) return;
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }
};
