#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "add rope 2 use rope 1 count rope".
int main() {
    Backpack pack;
    std::string command, item;
    while (std::cin >> command >> item) {
        int n = 0;
        if (command == "count") {
            print(pack.count(item));
        } else if (command == "add") {
            std::cin >> n;
            pack.add(item, n);
        } else {
            std::cin >> n;
            print(pack.use(item, n));
        }
    }
}
