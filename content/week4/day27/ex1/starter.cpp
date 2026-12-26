#include <iostream>
#include <stack>
using namespace std;

int main() {
    stack<int> s;
    for (int x : {5, 3, 4, 8, 1}) {
        while (!s.empty() && s.top() < x) {
            cout << s.top() << "<" << x << " ";
            s.pop();
        }
        s.push(x);
    }
    cout << "\n" << s.size() << " " << s.top() << "\n";
    return 0;
}
