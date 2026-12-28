**The idea:** there are two separate bugs, and fixing only one of them isn't enough.

**Bug 1: nothing changes outside.** `int a` is a copy, so the function shuffles its own copies and throws them away at the end. With `int& a`, the name `a` *is* the caller's variable.

**Bug 2: a value gets lost.** Follow the original lines with `1 2 3`:

| Line | a | b | c |
|---|---|---|---|
| start | 1 | 2 | 3 |
| `a = b` | 2 | 2 | 3 |
| `b = c` | 2 | 3 | 3 |
| `c = a` | 2 | 3 | **2** |

The first line overwrites the 1, so by the time `c` needs it, it's gone. Saving it first (`int saved = a;`) keeps it safe, and the result is `2 3 1`.

**Remember:** `x = y` destroys the old value of `x`. Before overwriting something you still need, save it. Swapping two variables needs a third one for the same reason.

**Cost:** O(1) time and memory.
