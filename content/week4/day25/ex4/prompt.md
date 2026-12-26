---
title: Best total
kind: write
hint: Use a map from name to total, and add each amount.
hint: Loop over the finished totals. Replace the best if the total is larger, or if it is equal and the name is smaller.
---
Write this function:

```cpp
string topSeller(const vector<string>& names, const vector<int>& amounts)
```

`names[i]` sold goods for `amounts[i]`. A name can appear several times. Return the name with the largest total. If there is a tie, return the name that comes first alphabetically.
