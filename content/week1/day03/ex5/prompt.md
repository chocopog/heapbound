---
title: Greatest common divisor
kind: write
hint: The simple way: try every number from 1 up to the smaller of the two, and remember the last one that divides both.
hint: The fast way: while b is not 0, replace (a, b) with (b, a % b). Then a is the answer.
---
Write this function:

```cpp
int gcd(int a, int b)
```

Return the largest number that divides both `a` and `b`. Both are positive. `gcd(12, 18)` is `6`.
