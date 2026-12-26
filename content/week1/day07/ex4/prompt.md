---
title: Letter tally
kind: write
hint: Make an array of 26 counters that all start at 0.
hint: Count with counts[c - 'a']++. Then scan the 26 counters for the largest, using > so the earlier letter wins ties.
---
Write this function:

```cpp
char mostCommon(const string& s)
```

Return the letter that appears most often in `s`. It holds only small letters and has at least one. If several letters tie, return the one that comes first in the alphabet.
