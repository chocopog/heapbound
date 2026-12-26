---
title: Odd nodes first
kind: write
hint: Build two lists at once, and join them at the end.
hint: Use two dummy nodes with two tails, and switch between them. At the end: oddTail->next = evenDummy.next and evenTail->next = nullptr.
---
Write this function:

```cpp
ListNode* oddFirst(ListNode* head)
```

Rearrange the nodes: first those at positions 1, 3, 5 and so on, then those at positions 2, 4, 6. Both groups keep their order. `5 6 7 8` becomes `5 7 6 8`.
