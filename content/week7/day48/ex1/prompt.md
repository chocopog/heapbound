---
title: Unique visitors
kind: write
hint: Which container forgets duplicates and answers "is it in there?"?
hint: Put yesterday in a set. For each name of today that is not in it, insert it into the same set and count it.
---
Write this function:

```cpp
int newVisitors(const vector<string>& yesterday, const vector<string>& today)
```

Return how many **different** people came today who were not there yesterday.
