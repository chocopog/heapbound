---
title: Number ranges
kind: write
hint: Let the constructor put the two ends in order. After that, no method has to worry about it.
hint: Two ranges overlap if each one starts before or where the other one ends: low <= other.high && other.low <= high.
---
Write this class:

```cpp
class Range {
public:
    Range(int a, int b);
    int length() const;
    bool contains(int x) const;
    bool overlaps(const Range& other) const;
};
```

A `Range` covers all whole numbers from the smaller end to the larger one, **both included**. The ends may be given in either order. `length` is how many numbers it covers, so `Range(5, 3)` has length 3. Two ranges overlap if at least one number is in both.
