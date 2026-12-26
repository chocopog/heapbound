---
title: Interleave
kind: write
hint: You need an index here, because you use the same position in both vectors.
hint: In each round, push a[i] and then b[i].
---
Write this function:

```cpp
vector<int> interleave(const vector<int>& a, const vector<int>& b)
```

Both vectors have the same size. Return `a[0], b[0], a[1], b[1], ...`. For `1 2` and `8 9`, return `1 8 2 9`.
