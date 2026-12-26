#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "push 4 push 9 pop front empty".
int main() {
    MyQueue q;
    std::string command;
    while (std::cin >> command) {
        if (command == "push") {
            int x;
            std::cin >> x;
            q.push(x);
        } else if (command == "pop") {
            print(q.pop());
        } else if (command == "front") {
            print(q.front());
        } else {
            print(q.empty());
        }
    }
}
