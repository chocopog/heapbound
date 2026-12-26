---
title: Best cut
kind: write
hint: First count all the ones. They are all on the right before you start.
hint: Move the cut along: a 0 adds one to the left score, and a 1 takes one from the right. Stop before the last character.
---
Write this function:

```cpp
int bestCut(const string& s)
```

`s` holds only `0` and `1`. Cut it into a left and a right part, neither of them empty. The score is the number of zeros on the left plus the number of ones on the right. Return the best score.

For `011101` the answer is `5`: cut into `0` and `11101`.
