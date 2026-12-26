---
title: Search in the tree
kind: write
hint: It is a binary search: each node tells you which side to go to.
hint: Loop: compare the node with the best so far, then go left if target is smaller than the node, otherwise right.
---
A **search tree** has a rule: everything in the left part of a node is smaller than the node, and everything in the right part is larger. Write this function:

```cpp
int closestInTree(TreeNode* root, int target)
```

Return the value in the search tree that is closest to `target`. If two are equally close, return the smaller one. The tree is not empty. Use the rule, so that you do not visit every node.
