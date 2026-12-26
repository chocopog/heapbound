---
title: Longest stretch with sum k
kind: write
hint: Negative values rule out the sliding window. What is left for sums of stretches?
hint: Store the first index of each prefix sum, with first[0] = -1. At each i, look for now - k.
---
Write this function:

```cpp
int longestWithSum(const vector<int>& nums, int k)
```

Values can be negative. Return the length of the longest stretch with a sum of exactly `k`, or `0` if there is none.

For `1 -1 5 -2 3` and `k = 3` the answer is `4`.
