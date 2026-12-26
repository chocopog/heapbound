---
title: Going in circles
kind: write
hint: Write a helper function that computes the sum of the squared digits.
hint: Keep a set of all numbers so far. Loop until the new number is already in it, counting the steps.
---
Write this function:

```cpp
int stepsUntilRepeat(int n)
```

In each step, replace `n` by the sum of the squares of its digits. Return how many steps you take until you reach a number you have already had. The starting number counts as had.

For `1`: the first step gives 1 again, so the answer is `1`. For `10`: 10, 1, 1 gives `2`.
