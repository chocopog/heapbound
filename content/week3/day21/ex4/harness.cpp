#include "solution.cpp"
#include "harness.h"
#include <memory>

static_assert(std::is_abstract_v<Account>, "Account must be abstract");
static_assert(std::has_virtual_destructor_v<Account>, "Account needs a virtual destructor");

// Input: the number of months, then accounts: "2 savings 1000 10 checking 50".
int main() {
    int months = 0;
    std::cin >> months;
    std::vector<std::unique_ptr<Account>> accounts;
    std::string kind;
    while (std::cin >> kind) {
        int balance = 0, percent = 0;
        std::cin >> balance;
        if (kind == "savings") {
            std::cin >> percent;
            accounts.push_back(std::make_unique<Savings>(balance, percent));
        } else {
            accounts.push_back(std::make_unique<Checking>(balance));
        }
    }
    for (int i = 0; i < months; i++) endMonth(accounts);
    for (const auto& account : accounts) print(account->getBalance());
}
