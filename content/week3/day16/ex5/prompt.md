---
title: Fractions that add up
kind: write
hint: Let the constructor do the shortening. Then every result of + and * is short automatically.
hint: a/b + c/d is (a*d + c*b) / (b*d). Return Fraction(..., ...) and divide both by their greatest common divisor in the constructor. gcd is in <numeric>.
---
Write this class:

```cpp
class Fraction {
public:
    Fraction(int top, int bottom);
    int top() const;
    int bottom() const;
    Fraction operator+(const Fraction& other) const;
    Fraction operator*(const Fraction& other) const;
};
```

A `Fraction` is always stored in its shortest form, so `Fraction(2, 4)` has `top` 1 and `bottom` 2. `top` is never negative and `bottom` is always positive. If `top` is 0, the shortest form is `0/1`.
