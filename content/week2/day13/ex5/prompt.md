---
title: Podium
kind: write
hint: Tie each name to its score before you sort, with a vector<pair<int, string>>.
hint: In the lambda: if the firsts differ, a.first > b.first. Otherwise a.second < b.second.
---
Write this function:

```cpp
vector<string> podium(const vector<string>& names, const vector<int>& scores)
```

`names[i]` scored `scores[i]`. Return the names from the highest score to the lowest. If scores are equal, sort those names alphabetically.
