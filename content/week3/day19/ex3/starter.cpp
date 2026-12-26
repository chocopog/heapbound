#include <memory>
#include <utility>
using namespace std;

class Hero {
public:
    void equip(unique_ptr<Weapon> next) {
        // TODO: take over next
    }
    unique_ptr<Weapon> drop() {
        return nullptr;  // TODO: hand over the weapon
    }
    int attack() const {
        return 1;  // TODO: use the weapon if there is one
    }

private:
    unique_ptr<Weapon> weapon;
};
