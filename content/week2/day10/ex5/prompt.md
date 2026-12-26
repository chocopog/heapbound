---
title: Short form
kind: write
hint: How many letters are left when you take away the first and the last?
hint: Join three pieces with +: word.substr(0, 1), to_string(...) and word.back().
---
Write this function:

```cpp
string shorten(const string& word)
```

If the word has more than 4 letters, return its first letter, the number of letters in between, and its last letter. Otherwise return it unchanged. `keyboard` becomes `k6d`.
