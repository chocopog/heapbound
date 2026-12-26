#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "day 5000 total best days".
int main() {
    StepCounter counter;
    std::string command;
    while (std::cin >> command) {
        if (command == "day") {
            int steps = 0;
            std::cin >> steps;
            counter.addDay(steps);
        } else if (command == "total") {
            print(counter.total());
        } else if (command == "best") {
            print(counter.best());
        } else {
            print(counter.days());
        }
    }
}
