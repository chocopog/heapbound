---
title: A queue from two stacks
kind: write
hint: Moving everything from one stack to another turns the order around.
hint: push goes to stack in. For pop and front: if stack out is empty, move everything from in to out. Then use out's top.
---
Write this class, using only two `stack<int>` members to store the data:

```cpp
class MyQueue {
public:
    void push(int x);
    int pop();        // remove the front value and return it
    int front();
    bool empty();
};
```

`pop` and `front` are never called when it is empty.
