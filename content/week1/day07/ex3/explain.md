**The idea:** don't move the zeros. Move everything else forward, then fill what's left with zeros. `place` is the next free box for a value you want to keep.

With `0 4 0 7`:

| Step | Array | place |
|---|---|---|
| start | 0 4 0 7 | 0 |
| i = 0, skip the 0 | 0 4 0 7 | 0 |
| i = 1, copy the 4 | 4 4 0 7 | 1 |
| i = 2, skip the 0 | 4 4 0 7 | 1 |
| i = 3, copy the 7 | 4 7 0 7 | 2 |
| fill with zeros | 4 7 0 0 | 4 |

**Is it safe to overwrite the array while reading it?** Yes. `place` moves only when `i` does, and sometimes stays behind, so it's never ahead of `i`. You only overwrite boxes you've already read.

**Why the order is kept:** values are copied from left to right and placed from left to right.

**What `a[place++]` means:** use the current `place` as the index, *then* add 1 to it.

**Compared with other ways:** swapping each zero step by step to the end also works, but takes O(n²). Collecting the values in a second array is O(n), but it needs extra memory and isn't "in place".

**Cost:** O(n) time, O(1) memory. The two loops together write each box at most twice.
