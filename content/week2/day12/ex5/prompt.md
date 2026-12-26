---
title: Rotate by k
kind: write
hint: If k is as big as the size, nothing changes. So start with k %= nums.size().
hint: Reverse everything, then reverse the first k values, then reverse the rest.
---
Write this function:

```cpp
void rotateRight(vector<int>& nums, int k)
```

Move the last `k` values to the front, in place. `1 2 3 4 5` with `k = 2` becomes `4 5 1 2 3`. `k` can be larger than the size. The vector is not empty.

Try it with three calls to `reverse`.
