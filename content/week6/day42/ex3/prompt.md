---
title: Flower bed
kind: write
hint: Walk from the left and plant as soon as you can. Waiting never helps.
hint: A place works if it is free, and its left and right neighbours are free or do not exist. After planting, set it to 1.
---
Write this function:

```cpp
bool canPlant(vector<int> bed, int n)
```

`bed` holds 0 (free) and 1 (planted). Two plants may never be direct neighbours. Can you plant `n` more?

For `1 0 0 0 1`, one more plant fits, but two do not.
