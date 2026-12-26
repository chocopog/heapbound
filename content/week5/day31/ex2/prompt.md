---
title: Unique values, in place
kind: fix
hint: Which element should x be compared with: its left neighbour, or the last one you kept?
hint: The first element has nothing before it. Keep x if write == 0 or x != nums[write - 1].
---
`nums` is sorted. `unique` should move each different value to the front once and return how many there are. Fix it.
