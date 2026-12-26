---
title: Three kinds of brackets
kind: write
hint: Push every opening bracket. A closing one must match the top.
hint: It gets shorter if you push the closing bracket you expect: for '(' push ')'. Then compare c with the top.
---
Write this function:

```cpp
bool wellFormed(const string& text)
```

`text` holds only the characters `()[]{}`. Return true if every bracket is closed by the right kind in the right order. `([])` is fine, `([)]` is not. An empty text is fine.
