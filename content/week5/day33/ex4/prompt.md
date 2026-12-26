---
title: Paint the stripes
kind: write
hint: For a given stretch, how many tiles need paint?
hint: Slide a window of size k that counts the W tiles, and keep the smallest count of all full windows.
---
Write this function:

```cpp
int paint(const string& tiles, int k)
```

`tiles` holds only `B` (black) and `W` (white). You want `k` black neighbours somewhere. Return the smallest number of white tiles you have to repaint.

For `WBBWWBBWBW` and `k = 7` the answer is `3`.
