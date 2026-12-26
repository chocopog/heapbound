#include "solution.cpp"
#include "harness.h"

static_assert(!std::is_copy_constructible_v<Pile>, "Pile must forbid the copy constructor");
static_assert(!std::is_copy_assignable_v<Pile>, "Pile must forbid the copy assignment");

// Input: a line of commands, such as "push 4 push 9 pop empty".
int main() {
    Pile pile;
    std::string command;
    while (std::cin >> command) {
        if (command == "push") {
            int x = 0;
            std::cin >> x;
            pile.push(x);
        } else if (command == "pop") {
            print(pile.pop());
        } else {
            print(pile.empty());
        }
    }
}
