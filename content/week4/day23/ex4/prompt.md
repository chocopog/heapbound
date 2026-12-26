---
title: Two prices
kind: write
hint: Standing at prices[i], which price do you need?
hint: Keep a map from price to index. Look up budget - prices[i] before you store prices[i].
---
Write this function:

```cpp
vector<int> twoPrices(const vector<int>& prices, int budget)
```

Return the indexes of two different items that cost exactly `budget` together, the smaller index first. There is always exactly one answer. Use a single loop.
