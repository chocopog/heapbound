---
title: Everything but me
kind: write
hint: The product of all others is (product of everything on the left) times (product of everything on the right).
hint: Fill the result with the left products in a first walk. In a second walk, from the back, multiply by a running right product. Products start at 1.
---
Write this function:

```cpp
vector<int> productOthers(const vector<int>& nums)
```

At each index, return the **product** of all other values. Do not use division, because the input may contain 0. There are at least 2 values.

`2 3 4` gives `12 8 6`.
