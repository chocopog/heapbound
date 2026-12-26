---
title: Almost a mirror
kind: write
hint: Two pointers inwards. What are your two choices at the first mismatch?
hint: Skip the left character or skip the right one. The part that remains must then be a perfect mirror. Write a helper isMirror(s, left, right).
---
Write this function:

```cpp
bool nearlyMirror(const string& s)
```

Return true if `s` reads the same in both directions after you delete **at most one** character. `abca` works: delete `b` or `c`.
