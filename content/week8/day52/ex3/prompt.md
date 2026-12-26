---
title: The missing pair
kind: write
hint: Count how often each number appears.
hint: Then go from 1 to n: a count of 2 is the double one, and a count of 0 is the missing one.
---
Write this function:

```cpp
vector<int> wrongList(const vector<int>& nums)
```

`nums` should hold every number from 1 to `n` once, but one number appears twice, and so another one is missing. Return the double one first, then the missing one. For `1 2 2 4` the answer is `2 3`.
