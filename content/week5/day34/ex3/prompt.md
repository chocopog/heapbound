---
title: Shortest stretch that is enough
kind: gap
hint: This is the "shortest" version: shrink while the window is still enough.
hint: while (sum >= target): first update best with the size, then subtract nums[left] and move left.
---
All values are positive. Return the length of the shortest stretch with a sum of at least `target`, or `0` if there is none.
