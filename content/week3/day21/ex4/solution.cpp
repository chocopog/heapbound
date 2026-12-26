#include <memory>
#include <vector>
using namespace std;

class Account {
public:
    explicit Account(int balance) : balance(balance) {}
    virtual ~Account() = default;
    virtual void endMonth() = 0;
    int getBalance() const { return balance; }

protected:
    int balance;
};

class Savings : public Account {
public:
    Savings(int balance, int percent) : Account(balance), percent(percent) {}
    void endMonth() override { balance += balance * percent / 100; }

private:
    int percent;
};

class Checking : public Account {
public:
    explicit Checking(int balance) : Account(balance) {}
    void endMonth() override {
        if (balance < 100) balance -= 5;
    }
};

void endMonth(vector<unique_ptr<Account>>& accounts) {
    for (auto& account : accounts) account->endMonth();
}
