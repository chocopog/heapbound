---
title: Two in a boat
kind: write
hint: Sort first. Who is the hardest person to place, and who is their best partner?
hint: The heaviest always takes a boat. The lightest joins if both fit. Move right every time, and left only if they joined.
---
Write this function:

```cpp
int boats(vector<int> weights, int limit)
```

A boat carries at most two people with a total weight of at most `limit`. No single person is heavier than `limit`. Return the smallest number of boats needed.

For `3 5 3 4` and limit `5` you need `4`. For `1 2 2 3` and limit `3` you need `3`.
