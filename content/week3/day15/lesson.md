---
title: Classes
topic: public, private, methods, objects
practice: Design Parking System | https://leetcode.com/problems/design-parking-system/
---
On day 11 a `struct` kept values together. A **class** goes one step further: it keeps the values **and the functions that work on them** together, and it decides who may touch what.

The class is the plan. An **object** is a thing built from that plan. From one class you can make as many objects as you like, and each has its own values.

## Worked example

```cpp
class Account {
public:
    void deposit(int amount) {
        if (amount > 0) balance += amount;
    }
    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }
    int getBalance() { return balance; }

private:
    int balance = 0;       // every new account starts at 0
};                         // <- this semicolon is required
```

And this is how you use it:

```cpp
Account mia, bo;           // two objects, two balances
mia.deposit(50);
mia.withdraw(80);          // false: refused
mia.getBalance();          // 50
bo.getBalance();           // 0
// mia.balance = 1000000;  // does not compile: private
```

- `balance` is a **member variable** (also called a field). It lives as long as its object.
- `deposit` is a **member function**, or **method**. You call it on an object, with a dot.
- Inside a method, plain `balance` means "the balance of the object I was called on".

## Why hide the data?

Hiding data behind methods is called **encapsulation**. An account has a rule: the balance is never negative. Such a rule is called an **invariant**.

If `balance` were public, any line of a big program could break the rule, and you would have to search everywhere for the culprit. Because it is private, only the methods of `Account` can break it. You check three short functions and you are done.

So design a class in this order:

1. What must always be true about this object?
2. What should people be able to **do** with it? Those are the public methods.
3. What must it **remember** for that? Those are the private members.

Do not write a "set" method for every member out of habit. `deposit` and `withdraw` protect the rule, while `setBalance` would throw it away again.

## struct or class?

There is only one difference: members of a `struct` are public unless you say otherwise, and members of a `class` are private. By custom:

- **struct:** plain data without a rule, such as a point or a search result.
- **class:** an object with a rule to protect.

## this

Every method secretly gets a pointer to its own object, called `this`. You rarely need it. `this->balance` and `balance` mean the same thing. You will learn what a pointer is on day 17.

## Objects are values

Copying an object copies all its members, just like copying an `int`:

```cpp
Account a;
a.deposit(10);
Account b = a;     // b is a separate account with 10
b.deposit(5);      // a still has 10
```

The rules from day 4 apply as well. A function with a parameter `Account a` changes only its own copy, and one with `Account& a` changes the original.

## In bigger programs

Real projects split a class into two files. The **header** `lamp.h` lists the methods, and `lamp.cpp` holds their bodies. Outside the class you write the class name and `::` in front:

```cpp
class Lamp {               // in lamp.h
public:
    void press();
private:
    bool on = false;
};

void Lamp::press() {       // in lamp.cpp
    on = !on;
}
```

Other files write `#include "lamp.h"` and can use the class without seeing the bodies. Here, everything goes into one file.

## Common mistakes

- Forgetting the `;` after the closing brace.
- Forgetting `public:`. Then nobody can call anything.
- Declaring the member again inside a method: `int balance = 0;` creates a **new local variable** that hides the member and vanishes at the end of the method.
