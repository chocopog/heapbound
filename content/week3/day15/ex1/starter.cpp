#include <iostream>
using namespace std;

class Counter {
public:
    void add(int n) { value += n; }
    void reset() { value = 0; }
    int get() { return value; }

private:
    int value = 0;
};

int main() {
    Counter a;
    a.add(2);
    Counter b = a;
    b.add(3);
    cout << a.get() << " " << b.get() << "\n";
    a.reset();
    a.add(1);
    cout << a.get() << " " << b.get() << "\n";
    return 0;
}
