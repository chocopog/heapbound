struct Account {
    int balance;
};
#include "solution.cpp"
#include "harness.h"

// Input: the two balances and the amount, such as "50 10 20".
int main() {
    std::string from, to;
    int amount = 0;
    std::cin >> from >> to >> amount;
    Account a{from == "-" ? 0 : std::stoi(from)}, b{to == "-" ? 0 : std::stoi(to)};
    print(transfer(from == "-" ? nullptr : &a, to == "-" ? nullptr : &b, amount));
    std::cout << (from == "-" ? "-" : std::to_string(a.balance)) << " "
              << (to == "-" ? "-" : std::to_string(b.balance)) << "\n";
}
