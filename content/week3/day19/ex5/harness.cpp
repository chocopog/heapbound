#include "solution.cpp"
#include "harness.h"
#include <stdexcept>

static_assert(!std::is_copy_constructible_v<IntList>, "IntList must forbid the copy constructor");
static_assert(!std::is_copy_assignable_v<IntList>, "IntList must forbid the copy assignment");

// Input: "push 4 get 0 size". "many 1000" pushes 0, 1, 2, ... 999.
int main() {
    IntList list;
    std::string command;
    while (std::cin >> command) {
        int n = 0;
        if (command == "size") {
            print(list.size());
            continue;
        }
        std::cin >> n;
        if (command == "push") {
            list.push(n);
        } else if (command == "many") {
            for (int i = 0; i < n; i++) list.push(i);
        } else {
            try {
                print(list.get(n));
            } catch (const std::out_of_range&) {
                std::cout << "out of range\n";
            }
        }
    }
}
