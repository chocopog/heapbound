---
title: Merge two lists
kind: write
hint: Build the result behind a dummy node, with a tail pointer.
hint: While both lists have nodes, attach the smaller one and move on in that list. At the end, attach whatever is left: tail->next = a ? a : b.
---
Write this function:

```cpp
ListNode* mergeLists(ListNode* a, ListNode* b)
```

Both lists are sorted. Join their nodes into one sorted list and return its head. `1 4` and `2 3 9` give `1 2 3 4 9`.
