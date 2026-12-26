---
title: Leap year
kind: write
hint: Test the most special rule first. If a year divides by 400, you are done.
hint: Three ifs in this order: 400 gives true, 100 gives false, 4 gives true. Otherwise false.
---
Write this function:

```cpp
bool isLeap(int year)
```

A year is a leap year if it divides by 4. The exception is years that divide by 100: those are leap years only if they also divide by 400.
