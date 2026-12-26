---
title: Backpack
kind: write
hint: Keep a private vector of a small struct with a name and an amount.
hint: Write a private helper that returns the index of a name, or -1. All three methods can use it.
---
Write this class:

```cpp
class Backpack {
public:
    void add(const string& item, int amount);
    bool use(const string& item, int amount);
    int count(const string& item);
};
```

`add` puts items in, and the same item can be added several times. `use` removes `amount` pieces and returns `true`. If there are not enough, it changes nothing and returns `false`. `count` returns how many pieces of an item there are, and 0 for an unknown one. Amounts are at least 1.
