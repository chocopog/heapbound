---
title: Closest pair of neighbours
kind: write
hint: The distance between two values is abs(a - b), from <cstdlib>.
hint: Start with the first two values as the best pair, then loop from the second pair on.
---
Write this function:

```cpp
pair<int, int> closestNeighbours(const vector<int>& nums)
```

Return the two neighbouring values with the smallest distance between them, in the order they appear. If there is a tie, return the first such pair. There are at least 2 values.

For `10 4 7 9 1`, return `7 9`.
