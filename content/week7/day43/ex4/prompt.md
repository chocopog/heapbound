---
title: Ways up the stairs
kind: write
hint: Your last move was 1 or 2 steps. So ways(n) = ways(n - 1) + ways(n - 2).
hint: Remember results in a vector or a map, or build them up from small to large in a loop.
---
Write this function:

```cpp
long long ways(int n)
```

You climb a staircase with `n` steps and take 1 or 2 steps at a time. Return how many different ways there are. `n` is from 1 to 80, so plain recursion is too slow. For `4` the answer is `5`.
