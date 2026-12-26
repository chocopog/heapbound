---
title: All choices
kind: write
hint: Write a helper with an index: count(nums, i, left) handles the values from i on, with the sum left still missing.
hint: Base case: at the end, return 1 if left is 0, otherwise 0. Step: the count when you skip nums[i] plus the count when you take it.
---
Write this function:

```cpp
int countSums(const vector<int>& nums, int target)
```

For each value you decide: take it, or leave it. Return how many of the possible choices have the sum `target`. There are at most 15 values.

For `1 2 3` and target `3` the answer is `2`: `3`, and `1 2`.
