#include <iostream>
using namespace std;

class Box {
public:
    Box() : size(1) { cout << "small\n"; }
    explicit Box(int s) : size(s * 2) { cout << "made " << s << "\n"; }
    int get() const { return size; }

private:
    int size;
};

int main() {
    Box a;
    Box b(4);
    Box c = b;
    cout << a.get() << " " << b.get() << " " << c.get() << "\n";
    return 0;
}
