---
title: Money transfer
kind: write
hint: Check everything that can go wrong before you change anything.
hint: if (from == nullptr || to == nullptr || from->balance < amount) return false; then use -> to change both.
---
This struct is already defined. Do not define it again:

```cpp
struct Account {
    int balance;
};
```

Write this function:

```cpp
bool transfer(Account* from, Account* to, int amount)
```

Move `amount` from one account to the other and return `true`. If one of the pointers is null, or `from` does not have enough money, change nothing and return `false`. `amount` is at least 1.

In the test input, `-` stands for a null pointer.
