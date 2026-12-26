---
title: Step counter
kind: write
hint: You need three private members: a sum, a maximum and a count. Give each one a starting value.
hint: addDay updates all three. The other methods return one member each.
---
Write this class:

```cpp
class StepCounter {
public:
    void addDay(int steps);
    int total();
    int best();
    int days();
};
```

`addDay` records the steps of one day (0 or more). `total` returns all steps together, `best` the most steps on a single day, and `days` how many days were recorded. With no days yet, all three return 0.
