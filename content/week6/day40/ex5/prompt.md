---
title: Ship in time
kind: write
hint: For a given capacity, count the days: when the next box does not fit, a new day starts.
hint: The capacity must be at least the heaviest box, and the sum of all boxes is always enough. Search between those two.
---
Write this function:

```cpp
int smallestShip(const vector<int>& boxes, int days)
```

Boxes are loaded in the given order. Each day the ship takes the next boxes, as long as their total weight is not above its capacity. Return the smallest capacity that ships everything within `days` days.

For `1 2 3 4 5` and `2` days the answer is `9`: first `1 2 3`, which weighs 6 (adding 4 would make 10), then `4 5`.
