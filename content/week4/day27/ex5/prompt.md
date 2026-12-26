---
title: Sea view
kind: write
hint: When a new house arrives, which earlier houses lose their view?
hint: Keep a vector as a stack. While its last house is not taller than the new one, pop it. Then push the new index.
---
Write this function:

```cpp
vector<int> seaView(const vector<int>& heights)
```

Houses stand in a row, and the sea is on the right. A house sees the sea if every house to its right is strictly lower. Return the indexes of those houses, from left to right.

For `4 2 3 1` the answer is `0 2 3`.
