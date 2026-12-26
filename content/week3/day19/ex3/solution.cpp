#include <memory>
#include <utility>
using namespace std;

class Hero {
public:
    void equip(unique_ptr<Weapon> next) { weapon = std::move(next); }
    unique_ptr<Weapon> drop() { return std::move(weapon); }
    int attack() const { return weapon ? weapon->power : 1; }

private:
    unique_ptr<Weapon> weapon;
};
