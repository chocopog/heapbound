---
title: Add one
kind: write
hint: Start at the last digit. When does the addition stop early?
hint: From the back: if the digit is below 9, add one and return. Otherwise set it to 0 and go on. If the loop ends, put a 1 in front.
---
Write this function:

```cpp
vector<int> addOne(vector<int> digits)
```

`digits` holds the digits of a large number, the first digit first. Add 1 and return the new digits. `1 2 9` becomes `1 3 0`, and `9 9` becomes `1 0 0`.
