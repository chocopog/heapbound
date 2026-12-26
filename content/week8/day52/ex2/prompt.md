---
title: Enough practice
kind: write
hint: "Shortest stretch that is enough" was a whole lesson.
hint: Grow on the right. While the sum is enough, measure, then shrink on the left.
---
Write this function:

```cpp
int shortestPlan(const vector<int>& minutes, int goal)
```

`minutes[i]` is how long you practised on day `i`, always more than 0. Return the smallest number of days **in a row** that adds up to at least `goal`, or `-1` if it is impossible.
