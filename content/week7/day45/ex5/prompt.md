---
title: No repeats
kind: write
hint: The head always stays. Do you need a dummy node here?
hint: Stand on node. While node->next has the same value, skip it. Otherwise move on. Check that head is not null.
---
Write this function:

```cpp
ListNode* uniqueList(ListNode* head)
```

The list is sorted. Keep only one node of each value, and return the head. `1 1 2 3 3` becomes `1 2 3`.
