---
title: Repeat within k steps
kind: gap
hint: last holds the previous index of each value.
hint: The value was seen before if last.count(nums[i]). Then compare i - last[nums[i]] with k.
---
Return true if some value appears twice with at most `k` places between the two indexes, that is, if their distance is at most `k`.
