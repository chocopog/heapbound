---
title: Remove every x
kind: gap
hint: You stand on node and look at node->next.
hint: If node->next->val == x, skip it with node->next = node->next->next and stay where you are. Otherwise move on.
---
Remove all nodes with the value `x` and return the head of the list. The dummy node is in place.
