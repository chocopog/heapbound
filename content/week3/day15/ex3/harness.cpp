#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "up 3 down 1 get".
int main() {
    Volume volume;
    std::string command;
    while (std::cin >> command) {
        int n = 0;
        if (command == "get") {
            print(volume.get());
        } else {
            std::cin >> n;
            if (command == "up") volume.up(n);
            else volume.down(n);
        }
    }
}
