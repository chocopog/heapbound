---
title: Word families
kind: write
hint: Let the map store where a group is: from the sorted word to its row number in the result.
hint: If the key is new, its row number is result.size(), and you push an empty row first. Then push the word into that row.
---
Write this function:

```cpp
vector<vector<string>> families(const vector<string>& words)
```

Group the words that are made of the same letters. Groups appear in the order of their first word, and the words inside a group keep their input order.

`tea tan ate nat` gives two rows: `tea ate` and `tan nat`.
