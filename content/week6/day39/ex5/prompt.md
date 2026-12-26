---
title: Lowest point
kind: write
hint: Ask each element: do you belong to the right part, the one that starts with the smallest value?
hint: An element belongs to the right part if it is <= nums.back(). The answers look like no no no yes yes yes.
---
Write this function:

```cpp
int lowest(const vector<int>& nums)
```

A sorted vector of different values was rotated: some values moved from the front to the back, such as `4 5 7 0 1 2`. Return the smallest value in O(log n). It may also not be rotated at all.
