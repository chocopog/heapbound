---
title: Clean the text
kind: write
hint: Removing one pair can create a new one. Which container is made for that?
hint: Use the result string as a stack. Two letters cancel if they differ, but tolower gives the same for both.
---
Write this function:

```cpp
string tidy(string s)
```

Again and again, remove two neighbouring characters if they are the same letter, one small and one capital, such as `aA` or `Bb`. Return what is left. `leEeetcode` becomes `leetcode`.
