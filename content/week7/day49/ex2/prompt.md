---
title: Swap in pairs
kind: write
hint: Think recursively: if the rest of the list after the first two nodes were already done, what would you do with these two?
hint: second = head->next; head->next = swapPairs(second->next); second->next = head; return second.
---
Write this function:

```cpp
ListNode* swapPairs(ListNode* head)
```

Swap every two neighbouring nodes. A single node at the end stays. `1 2 3 4 5` becomes `2 1 4 3 5`. Change the arrows, not the values.
