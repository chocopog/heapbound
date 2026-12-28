**The idea:** keep a "best so far" and let every new value challenge it. After looking only at `a`, it is both the smallest and the largest. Then `b` and `c` each get a chance to replace either one.

With `5 2 9`:

| After looking at | smallest | largest |
|---|---|---|
| 5 | 5 | 5 |
| 2 | 2 | 5 |
| 9 | 2 | 9 |

**Why start with `a` and not 0?** Zero might not be one of the values. For `5 2 9`, a `smallest` that starts at 0 stays 0, because nothing is below it. Starting from a real value is always safe.

**Compared with listing every order:** you could write `if (a <= b && a <= c) ... else if ...`. That works for three values, but gets long quickly and it's easy to forget a case with ties. "Best so far" needs just two more ifs per extra value, and it turns directly into a loop when you get to arrays.

**Cost:** O(1) time and memory.
