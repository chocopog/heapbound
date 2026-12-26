---
title: Join the meetings
kind: write
hint: Sort the rows. sort compares vectors by their first value, which is the start.
hint: Keep a result list. If a meeting starts at or before the end of the last result, extend that end with max. Otherwise add it.
---
Write this function:

```cpp
vector<vector<int>> joinMeetings(vector<vector<int>> meetings)
```

Each row is a meeting: start and end. Join all meetings that overlap or touch, and return the result sorted by start. `1 4`, `3 6` and `8 9` become `1 6` and `8 9`.
