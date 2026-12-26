---
title: Longest equal run
kind: write
hint: Keep two numbers: the length of the current run, and the best length so far.
hint: If a[i] equals a[i - 1] the run grows by one, otherwise it starts again at 1. Update best every round.
---
Write this function:

```cpp
int longestRun(const int a[], int n)
```

Return the length of the longest stretch of equal neighbours. For `1 1 4 4 4 2` the answer is `3`. For an empty array it is `0`.
