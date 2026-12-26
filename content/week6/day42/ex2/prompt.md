---
title: Closest values
kind: write
hint: Find the first value that is at least x. Which other element could be closer?
hint: Only two candidates remain: the one at the border and the one just before it. Check that both exist.
---
Write this function:

```cpp
int closestTo(const vector<int>& nums, int x)
```

`nums` is sorted and not empty. Return the value closest to `x`. If two are equally close, return the smaller one. Aim for O(log n).
