---
title: Ones with repairs
kind: write
hint: Say it differently: find the longest stretch with at most k zeros.
hint: Count the zeros in the window. While there are more than k, move left, and lower the count if a zero leaves.
---
Write this function:

```cpp
int longestOnes(const vector<int>& bits, int k)
```

`bits` holds only 0 and 1. You may turn at most `k` zeros into ones. Return the length of the longest stretch of ones you can get.

For `1 0 1 1 0 0 1` and `k = 1` the answer is `4`.
