---
title: Shuffled inside
kind: write
hint: The window has the size of word. What do you need to know about it?
hint: Keep two vector<int>(26), one with the letter counts of word and one for the window. Vectors can be compared with ==.
---
Write this function:

```cpp
bool shuffledInside(const string& word, const string& text)
```

Does `text` contain the letters of `word` as a stretch of neighbours, in any order? For `abc` and `xxcabyy` the answer is true, because of `cab`. All letters are small.
