---
title: Merge into the free space
kind: write
hint: From the front you would overwrite values of a. Where is the free space?
hint: Three indexes: i = n - 1, j = b.size() - 1, and place at the very end. Put the larger value at place. Stop when b is used up.
---
Write this function:

```cpp
void mergeInto(vector<int>& a, int n, const vector<int>& b)
```

The first `n` values of `a` are sorted. After them, `a` has exactly `b.size()` free places, filled with zeros. `b` is sorted too. Merge `b` into `a`, so that all of `a` is sorted. Do not use another vector.

`a = 1 5 0 0`, `n = 2`, `b = 2 9` gives `1 2 5 9`.
