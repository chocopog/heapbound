---
title: Buy low, sell high
kind: write
hint: If you sell today, on which earlier day would you like to have bought?
hint: Walk once. Keep the lowest price so far, and compare today's price minus that with the best profit.
---
Write this function:

```cpp
int bestProfit(const vector<int>& prices)
```

`prices[i]` is the price on day `i`. Buy once and sell once, on a later day. Return the largest profit, or `0` if no trade makes money.

For `7 1 5 3 6 4` the answer is `5`.
