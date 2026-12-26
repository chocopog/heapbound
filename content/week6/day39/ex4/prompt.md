---
title: How many of them?
kind: write
hint: The number is (first index above x) - (first index at least x).
hint: Write one helper, firstAtLeast(nums, target). For whole numbers, "above x" is the same as "at least x + 1".
---
Write this function:

```cpp
int howMany(const vector<int>& nums, int x)
```

`nums` is sorted. Return how often `x` appears, in O(log n). Write the binary search yourself, without `lower_bound`.
