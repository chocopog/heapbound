---
title: Roman numbers
kind: write
hint: Put the symbols and values in a map. When is a symbol subtracted?
hint: Look at the next symbol: if its value is larger, subtract the current one. Otherwise add it.
---
Write this function:

```cpp
int fromRoman(const string& s)
```

The symbols are I = 1, V = 5, X = 10, L = 50, C = 100, D = 500 and M = 1000. Normally you add them up. But if a smaller symbol stands directly before a larger one, it is subtracted: `IV` is 4 and `XC` is 90. The input is valid.
