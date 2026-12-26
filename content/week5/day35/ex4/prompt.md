---
title: One letter changed
kind: write
hint: In a window, which letter would you keep, and how many must you replace?
hint: You replace size minus the count of the most common letter. While that is more than k, shrink. Finding the largest of 26 counts each time is fast enough.
---
Write this function:

```cpp
int sameAfterChanges(const string& s, int k)
```

You may replace at most `k` characters of `s` with other letters. Return the length of the longest stretch of equal letters you can get. All letters are capitals.

For `AABABBA` and `k = 1` the answer is `4`.
