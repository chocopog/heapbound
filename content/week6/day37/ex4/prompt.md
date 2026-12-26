---
title: Equal halves
kind: write
hint: Count a 1 as +1 and a 0 as -1. Which sum are you looking for now?
hint: You look for equal prefixes, as far apart as possible. Store the first index of each prefix, starting with first[0] = -1.
---
Write this function:

```cpp
int balancedStretch(const vector<int>& bits)
```

`bits` holds only 0 and 1. Return the length of the longest stretch with as many zeros as ones. For `0 1 1 0 1 1` the answer is `4`.
