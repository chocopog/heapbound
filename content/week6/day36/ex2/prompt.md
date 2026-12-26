---
title: Range sums
kind: fix
hint: Write down prefix for a small input and work out one range by hand.
hint: prefix[i] covers the first i values. To include index r you need prefix[r + 1], and l itself must not be subtracted.
---
Each row of `asks` holds `l` and `r`. `answer` should return the sum from index `l` to `r`, both included, for every row. It is off by some elements. Fix it.
