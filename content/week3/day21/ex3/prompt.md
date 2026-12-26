---
title: A pile of boxes
kind: write
hint: Each box is a node with a value and a pointer to the box below. The object needs to remember only the top box.
hint: push: top = new Box{x, top}. pop: save the value and the box below, delete the top box, then move down. The destructor pops until the pile is empty.
---
Write this class. Every value gets its own heap object, and you may not use any container:

```cpp
class Pile {
public:
    ~Pile();
    void push(int x);
    int pop();
    bool empty() const;
};
```

`push` puts a value on top. `pop` removes the top value and returns it. It is never called on an empty pile. When a `Pile` dies, all remaining boxes must be deleted. Forbid copying.

If you declare a copy constructor, even a deleted one, you also need `Pile() = default;`.
