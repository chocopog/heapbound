#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "push 4 push 9 largest pop top".
int main() {
    MaxStack s;
    std::string command;
    while (std::cin >> command) {
        if (command == "push") {
            int x;
            std::cin >> x;
            s.push(x);
        } else if (command == "pop") {
            s.pop();
        } else if (command == "top") {
            std::cout << s.top() << "\n";
        } else {
            std::cout << s.largest() << "\n";
        }
    }
}
