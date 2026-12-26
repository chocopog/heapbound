#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "add 5 take 3 count".
int main() {
    PiggyBank bank;
    std::string command;
    while (std::cin >> command) {
        int n = 0;
        if (command == "count") {
            print(bank.count());
        } else if (command == "add") {
            std::cin >> n;
            bank.add(n);
        } else {
            std::cin >> n;
            print(bank.take(n));
        }
    }
}
