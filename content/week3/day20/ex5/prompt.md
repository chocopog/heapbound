---
title: Stacking discounts
kind: write
hint: Make apply pure virtual in Discount, and do not forget the virtual destructor. finalPrice needs only a loop.
hint: In finalPrice: for (const auto& d : discounts) price = d->apply(price);
---
Design a small family of classes yourself:

- `Discount`: an abstract class with the method `int apply(int price) const`, which returns the new price.
- `PercentOff(int percent)`: takes off that many percent. The reduction is `price * percent / 100`, with integer division.
- `AmountOff(int amount)`: takes off a fixed amount. The price never goes below 0.

Then write this function, which applies all discounts from first to last:

```cpp
int finalPrice(int price, const vector<unique_ptr<Discount>>& discounts)
```

It must not know which kinds of discount exist.
