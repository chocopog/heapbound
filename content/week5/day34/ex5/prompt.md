---
title: Two baskets
kind: write
hint: It is the longest stretch with at most two different values.
hint: Keep a map from fruit to count. When a count falls to 0, erase the key, so that size() tells you the number of kinds.
---
Write this function:

```cpp
int twoBaskets(const vector<int>& fruits)
```

You walk along a row of trees and pick one fruit from each, without skipping any. You have two baskets, and each holds only one kind of fruit. You choose where to start and stop. Return the largest number of fruits you can collect.

For `1 2 3 2 2` the answer is `4`.
