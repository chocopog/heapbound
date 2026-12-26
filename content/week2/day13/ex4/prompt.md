---
title: Smallest gap
kind: write
hint: After sorting, where can the two closest values be?
hint: Sort, then loop once over neighbours and keep the smallest nums[i + 1] - nums[i].
---
Write this function:

```cpp
int smallestGap(vector<int> nums)
```

Return the smallest difference between any two values. There are at least 2 values and up to 50,000 of them, so comparing every pair is too slow.

For `30 5 20 9` the answer is `4`, from 5 and 9.
