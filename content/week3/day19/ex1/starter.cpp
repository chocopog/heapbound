#include <iostream>
using namespace std;

class Noisy {
public:
    explicit Noisy(char n) : name(n) { cout << "+" << name << "\n"; }
    ~Noisy() { cout << "-" << name << "\n"; }

private:
    char name;
};

int main() {
    Noisy a('A');
    Noisy b('B');
    {
        Noisy c('C');
    }
    cout << "end\n";
    return 0;
}
