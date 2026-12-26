---
title: Remove from the end
kind: write
hint: To remove a node you must stand one before it. What if it is the head?
hint: Start both pointers at a dummy node, and give front a head start of k + 1 steps. When front is null, skip back->next.
---
Write this function:

```cpp
ListNode* removeFromEnd(ListNode* head, int k)
```

Remove the `k`-th node from the end and return the head. The list has at least `k` nodes. `1 2 3 4 5` with `k = 2` becomes `1 2 3 5`.
