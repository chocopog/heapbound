---
title: Common start
kind: write
hint: Start with the whole first word, and shorten it as long as it does not fit.
hint: For each word, while word.substr(0, start.size()) != start, remove the last character of start.
---
Write this function:

```cpp
string commonStart(const vector<string>& words)
```

Return the longest beginning that all words share. For `flower flow flight` it is `fl`. There is at least one word.
