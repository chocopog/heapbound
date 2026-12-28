**The idea:** the loop compares each value with its right neighbour, `a[i + 1]`. The last value has no right neighbour, so the loop has to stop one step earlier.

With `n = 4`, the valid indexes are 0 to 3:

| i | compares | |
|---|---|---|
| 0 | `a[0]` and `a[1]` | fine |
| 1 | `a[1]` and `a[2]` | fine |
| 2 | `a[2]` and `a[3]` | fine |
| 3 | `a[3]` and `a[4]` | **`a[4]` doesn't exist** |

Four values have only three neighbouring pairs. `i + 1 < n` says exactly what you need: "the index I'm about to read must be valid".

**Why it's sneaky:** C++ doesn't check array bounds. Without the sanitizer, the program would read whatever sits in memory after the array, and might seem to work.

**Why neighbours are enough:** if every value is at least as big as the one before it, the whole array must be in order. There's no need to compare every value with every other one, which would be O(n²).

**Remember:** when a loop uses `a[i + 1]`, check the condition against `i + 1`, not `i`.

**Cost:** O(n) time, O(1) memory. It stops early at the first pair that's out of order.
