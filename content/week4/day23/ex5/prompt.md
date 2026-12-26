---
title: Same pattern
kind: write
hint: One map from a's letters to b's letters is not enough: "ab" and "cc" would slip through.
hint: Use two maps, one for each direction, and check both at every position.
---
Write this function:

```cpp
bool samePattern(const string& a, const string& b)
```

Both strings have the same length. Return true if you can turn `a` into `b` by replacing each letter with always the same letter, and no two letters become the same one. `egg` and `add` match. `foo` and `bar` do not.
