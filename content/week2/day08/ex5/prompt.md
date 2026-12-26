---
title: Rotate right by one
kind: write
hint: Which value would be overwritten first? Save it before the loop.
hint: Go from the back to the front: nums[i] = nums[i - 1]. Then put the saved value in nums[0].
---
Write this function:

```cpp
void rotateOne(vector<int>& nums)
```

Move every value one place to the right, in place. The last value wraps around to the front. `1 2 3 4` becomes `4 1 2 3`. The vector may be empty.
