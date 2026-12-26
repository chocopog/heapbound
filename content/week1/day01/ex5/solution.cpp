#include <iostream>
using namespace std;

int main() {
    int amount;
    cin >> amount;
    int tens = amount / 10;
    amount %= 10;
    int fives = amount / 5;
    int ones = amount % 5;
    cout << tens << " " << fives << " " << ones << "\n";
    return 0;
}
