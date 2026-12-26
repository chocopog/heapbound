---
title: Merge that forgets
kind: fix
hint: When one vector runs out, the other may still have values.
hint: Loop while both have values (&&), then add what is left of a, then what is left of b.
---
Both vectors are sorted. `mergeSorted` should return one sorted vector with all values. It loses some, and it can read past the end. Fix it.
