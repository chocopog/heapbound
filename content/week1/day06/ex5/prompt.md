---
title: Squeeze repeats
kind: write
hint: Add a character only when it differs from the one before it.
hint: The result itself remembers the last character you kept: result.back(). Check that it is not empty first.
---
Write this function:

```cpp
string squeeze(const string& s)
```

Replace every run of the same character with a single one. `aaabbca` becomes `abca`.
