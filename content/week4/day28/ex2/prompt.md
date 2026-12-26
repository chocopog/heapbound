---
title: Typing with backspace
kind: write
hint: Write a helper function that returns the final text of one string.
hint: A string can be its own stack: push_back, pop_back and empty.
---
Write this function:

```cpp
bool sameAfterTyping(const string& a, const string& b)
```

A `#` means backspace: it deletes the character before it, if there is one. Return true if both strings end up as the same text. `ab#c` and `ac` are equal.
