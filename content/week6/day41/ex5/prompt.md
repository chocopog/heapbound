---
title: Three that add up
kind: write
hint: Fix one element. What remains is a pair problem that you have solved before.
hint: Sort. For each i, run two pointers inwards from i + 1 and the end, looking for target - nums[i].
---
Write this function:

```cpp
bool threeSum(vector<int> nums, int target)
```

Are there three elements at different positions with the sum `target`? There are up to 2,000 values, so three nested loops are too slow.
