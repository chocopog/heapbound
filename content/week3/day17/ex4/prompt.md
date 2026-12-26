---
title: Point at the largest
kind: write
hint: Handle the empty vector first. Then keep a pointer to the best element so far, not its value.
hint: int* best = &nums[0]; and in the loop: if (nums[i] > *best) best = &nums[i];
---
Write this function:

```cpp
int* largest(vector<int>& nums)
```

Return a pointer to the largest element **inside the vector**. If it appears more than once, point to the first one. For an empty vector, return `nullptr`.

The tests set the element you point to to 0 and then print the vector. For `3 9 4` they expect `3 0 4`.
