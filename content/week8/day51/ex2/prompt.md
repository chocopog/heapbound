---
title: Range summary
kind: write
hint: For each run you need its start. When does a run end?
hint: At index i, move j forward while nums[j + 1] == nums[j] + 1. Write one label, then continue at j + 1.
---
Write this function:

```cpp
vector<string> summarize(const vector<int>& nums)
```

`nums` is sorted, without duplicates. Join runs of consecutive numbers: `0 1 2 4 5 7` becomes `0->2 4->5 7`.
