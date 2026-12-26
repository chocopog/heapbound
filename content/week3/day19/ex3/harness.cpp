struct Weapon {
    int power;
};
#include "solution.cpp"
#include "harness.h"

// Input: a line of commands, such as "equip 7 attack drop attack".
int main() {
    Hero hero;
    std::string command;
    while (std::cin >> command) {
        if (command == "equip") {
            int power = 0;
            std::cin >> power;
            hero.equip(std::make_unique<Weapon>(Weapon{power}));
        } else if (command == "attack") {
            print(hero.attack());
        } else {
            std::unique_ptr<Weapon> dropped = hero.drop();
            if (dropped) std::cout << "dropped " << dropped->power << "\n";
            else std::cout << "dropped nothing\n";
        }
    }
}
