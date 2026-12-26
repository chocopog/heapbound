---
title: Doors that close themselves
kind: write
hint: The class must remember which counter it belongs to. A member can be a reference: int& counter;
hint: Bind the reference in the initializer list, add 1 in the constructor and subtract 1 in the destructor. Then = delete the copy constructor and the copy assignment.
---
A program counts how many visitors are inside. Write an RAII class that makes it impossible to forget one:

```cpp
class Visit {
public:
    explicit Visit(int& counter);
    ~Visit();
};
```

Creating a `Visit` adds 1 to the caller's `counter`. When the `Visit` dies, it subtracts 1 again. A copy would subtract twice, so **forbid copying**: both the copy constructor and the copy assignment.
