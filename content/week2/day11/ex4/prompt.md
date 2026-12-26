---
title: Highest point
kind: write
hint: Keep the current height in one variable and the best {height, steps} in a pair.
hint: After adding steps[i], you have taken i + 1 steps.
---
Write this function:

```cpp
pair<int, int> highestPoint(const vector<int>& steps)
```

You start at height 0. Each step changes your height by that amount. Return the greatest height you reach and the number of steps you had taken when you first reached it. The start counts, with 0 steps.

For `3 -1 4 -2` the heights are 0, 3, 2, 6, 4. Return `6 3`.
