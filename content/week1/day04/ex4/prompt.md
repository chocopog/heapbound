---
title: Clamp in place
kind: write
hint: void means there is nothing to return. You change value directly.
hint: Two ifs are enough: one compares with low, the other with high.
---
Write this function:

```cpp
void clamp(int& value, int low, int high)
```

It forces `value` into the range from `low` to `high`. A value that is too small becomes `low`, one that is too big becomes `high`, and anything else stays the same.
