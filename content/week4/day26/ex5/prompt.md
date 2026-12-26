---
title: Postfix calculator
kind: write
hint: Push numbers. An operator takes two numbers off the stack and pushes the result.
hint: The first one you pop is the right-hand side. For minus, compute left - right.
---
Write this function:

```cpp
int calculate(const vector<string>& tokens)
```

In postfix notation the operator comes after its two numbers: `3 4 +` means `3 + 4`. Support `+`, `-` and `*`. The input is always valid.

`5 1 2 + -` is `5 - (1 + 2)`, which is `2`.
