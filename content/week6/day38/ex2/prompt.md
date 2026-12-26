---
title: The search that hangs
kind: fix
hint: Try it with one element, then with two elements and the target on the right.
hint: low < high skips the last candidate, and low = mid may not move at all.
---
`search` should return the index of `target`, or `-1`. It misses some values, and for others it never ends. Fix it.
