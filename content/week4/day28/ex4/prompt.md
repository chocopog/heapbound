---
title: Three most frequent
kind: write
hint: Count with a map, copy the pairs into a vector, and sort that.
hint: vector<pair<string, int>> items(count.begin(), count.end()); then sort with a lambda and take up to three.
---
Write this function:

```cpp
vector<string> topThree(const vector<string>& words)
```

Return the three most frequent words, the most frequent first. Words with equal counts are ordered alphabetically. If there are fewer than three different words, return all of them.
