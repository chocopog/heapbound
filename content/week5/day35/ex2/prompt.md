---
title: Most water
kind: write
hint: Start with the widest pair. Moving inwards makes it narrower, so only a higher lower wall can help.
hint: Move the pointer at the lower wall, because with that wall you can never do better.
---
Write this function:

```cpp
int mostWater(const vector<int>& walls)
```

`walls[i]` is the height of a wall at position `i`. Choose two walls. The water between them is as high as the lower wall, and as wide as the distance between them. Return the largest amount of water.

For `1 8 6 2 5 4 8 3 7` the answer is `49`.
