---
title: Sorted squares
kind: write
hint: Where are the largest squares: in the middle or at the ends?
hint: Fill the result from the back. Compare the squares at left and right, place the larger one, and move that pointer.
---
Write this function:

```cpp
vector<int> sortedSquares(const vector<int>& nums)
```

`nums` is sorted and can hold negative values. Return the squares of all values, also sorted. Do it in O(n), without calling `sort`. `-4 -1 0 3` gives `0 1 9 16`.
