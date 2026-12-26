---
title: End of the month
kind: write
hint: Account needs a virtual endMonth, a virtual destructor, and a balance that derived classes can change.
hint: Make the balance protected, or offer a protected method that changes it. The function endMonth(accounts) is one loop.
---
Write three classes and a function:

- `Account(int balance)`: abstract, with `void endMonth()` and `int getBalance() const`.
- `Savings(int balance, int percent)`: at the end of a month, the balance grows by `balance * percent / 100`.
- `Checking(int balance)`: at the end of a month, a fee of 5 is taken off if the balance is below 100. The balance may become negative.

```cpp
void endMonth(vector<unique_ptr<Account>>& accounts)
```

The function runs the end of the month once for every account.
