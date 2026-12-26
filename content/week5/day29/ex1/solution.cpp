#include <iostream>
#include <queue>
using namespace std;

int main() {
    queue<int> q;
    for (int i = 1; i <= 4; i++) q.push(i);
    while (q.size() > 1) {
        q.push(q.front());
        q.pop();
        cout << q.front() << " ";
        q.pop();
    }
    cout << "\n" << q.front() << " " << q.back() << "\n";
    return 0;
}
