---
title: Smallest divisor
kind: write
hint: A larger divisor makes the sum smaller. So the divisors look like no no yes yes.
hint: low = 1 and high = the largest value, which turns every result into 1. Write a helper that computes the sum for one divisor.
---
Write this function:

```cpp
int smallestDivisor(const vector<int>& nums, int limit)
```

Choose a divisor, divide every value by it, round each result **up**, and add the results. Return the smallest divisor for which the sum is at most `limit`. All values are positive, and `limit` is at least the number of values.

For `1 2 5 9` and limit `6` the answer is `5`.
