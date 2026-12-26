---
title: Longest streak
kind: write
hint: Put everything in a set. Which numbers can be the start of a run?
hint: x starts a run if x - 1 is missing. From there, count upwards while x + length is in the set.
---
Write this function:

```cpp
int longestStreak(const vector<int>& nums)
```

Return the length of the longest run of consecutive numbers that you can pick from `nums`, in any order. For `10 4 20 1 3 2` the run is 1, 2, 3, 4, so the answer is `4`. Try to do it without sorting.
