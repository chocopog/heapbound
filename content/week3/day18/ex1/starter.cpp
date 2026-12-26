#include <iostream>
using namespace std;

int main() {
    int* a = new int(5);
    int* b = a;
    *b = 6;
    int* c = new int(*a);
    *c += 10;
    cout << *a << " " << *b << " " << *c << "\n";
    delete a;
    a = c;
    *a = 1;
    cout << *c << "\n";
    delete c;
    return 0;
}
