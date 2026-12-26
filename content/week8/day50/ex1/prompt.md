---
title: Summer job
kind: write
hint: A stretch of fixed size with the largest sum: which pattern is that?
hint: Slide a window: add pay[i], subtract pay[i - days], and compare once the window is full. Start best with the first full window.
---
Write this function:

```cpp
int bestDays(const vector<int>& pay, int days)
```

`pay[i]` is what you earn on day `i`. You work exactly `days` days **in a row**. Return the most you can earn.
