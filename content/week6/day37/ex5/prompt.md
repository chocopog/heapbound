---
title: Divisible stretches
kind: write
hint: The difference of two prefixes is divisible by k when both have the same remainder.
hint: Use the counting code from the lesson, but store now % k and look for the same remainder.
---
Write this function:

```cpp
int divisible(const vector<int>& nums, int k)
```

Return how many stretches have a sum that is divisible by `k`. All values are zero or more, and `k` is at least 1.

For `4 5 0 3 1` and `k = 5` the answer is `3`: `5`, `0` and `5 0`.
