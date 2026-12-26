---
title: Neighbouring values
kind: write
hint: Does the order of the values matter? Which signal in the table fits?
hint: Count every value. For each value x where x + 1 also exists, the group has count[x] + count[x + 1] values.
---
Write this function:

```cpp
int harmony(const vector<int>& nums)
```

Pick some of the values so that the largest and the smallest differ by **exactly** 1. Return the largest number of values you can pick, or `0` if it is impossible. They do not have to be next to each other.

For `1 3 2 2 5 2 3 7` the answer is `5`: `3 2 2 2 3`.
