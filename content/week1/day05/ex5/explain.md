**The idea:** walk through once and remember two things: how long the run you're in is (`run`), and the longest you've seen (`best`).

- Same value as the one before: the run grows by 1.
- Different value: a new run starts, and it already has length 1, because the value itself counts.

With `1 1 4 4 4 2`:

| value | 1 | 1 | 4 | 4 | 4 | 2 |
|---|---|---|---|---|---|---|
| run | 1 | 2 | 1 | 2 | 3 | 1 |
| best | 1 | 2 | 2 | 2 | **3** | 3 |

**Why update `best` every round?** If you only updated it when a run *ends*, you'd miss a run that reaches the end of the array, as in `1 4 4 4`.

**Why `i > 0 &&` comes first:** for `i = 0` there's no `a[i - 1]`. `&&` stops as soon as its left side is false, so the bad read never happens. The other way round, it would.

**Compared with the direct way:** you could start at every position and count how far the run goes. That's correct too, but it can take O(n²) steps when many values are equal, because it counts the same run again and again.

**Cost:** O(n) time, O(1) memory. An empty array never enters the loop, so it returns 0.
