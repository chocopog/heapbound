---
title: Odds behind evens
kind: write
hint: Copying would overwrite odd values, and they must survive. What can you do instead of copying?
hint: Use swap(nums[write], nums[read]) whenever nums[read] is even.
---
Write this function:

```cpp
void evensFirst(vector<int>& nums)
```

Move all even values to the front, in place and without a second vector. The even values keep their order. The odd values may end up in any order, so the tests check only that the evens come first in the right order and that no value is lost.
