---
title: Unpack the text
kind: write
hint: When a [ opens, you must remember two things for later: the text so far, and the number.
hint: Keep a stack of pairs {text before, number}. At ], pop it and set text = before + number copies of the current text.
---
Write this function:

```cpp
string unpack(const string& s)
```

`3[ab]` means `ababab`. Brackets can be nested: `2[a2[b]]` is `abbabb`. The input is always valid, and digits appear only as repeat counts.
