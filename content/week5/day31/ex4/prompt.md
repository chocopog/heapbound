---
title: At most twice
kind: write
hint: Use the reader and writer. When is it wrong to keep x?
hint: x is the third copy if the element two places before the write position is also x. So keep x if write < 2 or x != nums[write - 2].
---
Write this function:

```cpp
int atMostTwice(vector<int>& nums)
```

`nums` is sorted. Edit it in place so that every value appears at most twice, and return the new length. `1 1 1 2 3 3 3` becomes `1 1 2 3 3`.
