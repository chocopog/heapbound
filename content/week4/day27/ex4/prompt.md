---
title: A stack that knows its largest
kind: write
hint: When a value is pushed, the largest so far is easy to compute. Where could you keep it?
hint: Use a stack of pairs: {value, largest up to here}. After a pop, the new top still knows its own largest.
---
Write this class:

```cpp
class MaxStack {
public:
    void push(int x);
    void pop();
    int top();
    int largest();
};
```

`largest` returns the largest value currently in the stack. Do not search for it: every method should take O(1). `pop`, `top` and `largest` are never called on an empty stack.
