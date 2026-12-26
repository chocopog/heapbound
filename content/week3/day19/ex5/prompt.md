---
title: Build your own vector
kind: write
hint: Keep three members: the pointer, how many places there are, and how many are used.
hint: When push finds no free place, make a new array twice as large, copy the values, delete[] the old one and move the pointer. Watch out for a capacity of 0.
---
Now you build what `vector` does inside. Write this class **without** `vector`:

```cpp
class IntList {
public:
    IntList();
    ~IntList();
    void push(int x);
    int get(int i) const;
    int size() const;
};
```

It starts empty and grows as needed. `push` adds a value at the end. `get` returns the value at index `i`. If `i` is not a valid index, it throws `out_of_range` (from `<stdexcept>`). Forbid copying, as in the last exercise.
