---
title: Endless power
kind: fix
hint: Which exponent is the smallest possible one, and what is the answer for it?
hint: The base case is exponent == 0, with the answer 1. The step is base * power(base, exponent - 1).
---
`power` should compute `base` to the power of `exponent`, which is zero or more. It never stops, and it would be wrong even if it did. Fix it.
