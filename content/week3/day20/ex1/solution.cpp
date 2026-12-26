#include <iostream>
using namespace std;

class Animal {
public:
    virtual ~Animal() = default;
    virtual string sound() const { return "..."; }
    string kind() const { return "animal"; }
};

class Cat : public Animal {
public:
    string sound() const override { return "meow"; }
    string kind() const { return "cat"; }
};

int main() {
    Cat cat;
    const Animal& a = cat;
    Animal b = cat;
    cout << cat.sound() << " " << cat.kind() << "\n";
    cout << a.sound() << " " << a.kind() << "\n";
    cout << b.sound() << " " << b.kind() << "\n";
    return 0;
}
