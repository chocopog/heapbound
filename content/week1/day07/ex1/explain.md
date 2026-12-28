**The idea:** keep the best *and* the second best while you walk through. The original had three bugs:

1. **The loop goes too far.** `i <= n` reads `a[n]`, which is past the end.
2. **The old best is forgotten.** When a new best arrives, the old best becomes second. For `3 9`, the original sets `best` to 9 but leaves `second` at 0. The 3 is lost.
3. **Starting at 0 breaks negative numbers.** For `-5 -2 -9`, nothing is greater than 0, so it returns 0, which isn't even in the array.

**Why the order of these lines matters:**

```cpp
second = best;   // first move the old best down
best = a[i];     // then overwrite it
```

The other way round, both would end up with the same value.

With `3 9 5 12`:

| After looking at | best | second |
|---|---|---|
| 3 and 9 | 9 | 3 |
| 5 | 9 | 5 |
| 12 | 12 | 9 |

**Compared with sorting:** sorting and taking the second-to-last value is easier to write, but costs O(n log n), and you'd need a copy because the array is `const`. One walk is enough.

**Cost:** O(n) time, O(1) memory.
