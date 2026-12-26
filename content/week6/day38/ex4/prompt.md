---
title: Search from memory
kind: write
hint: Write the normal search first and close the lesson while you do it.
hint: Add one to a counter each time you compute mid. Return the counter instead of mid or -1.
---
Write this function:

```cpp
int looks(const vector<int>& nums, int target)
```

`nums` is sorted, from smallest to largest. Do a normal binary search for `target`, with `mid = low + (high - low) / 2`. Return how many times you looked at a middle element, whether you found the target or not.

For `1 3 5 7` and `7`: the middles are 3, 5 and 7, so the answer is `3`.
