---
title: Path with a sum
kind: write
hint: Going down, the remaining target gets smaller by root->val.
hint: Null: false. Leaf: is val equal to target? Otherwise ask the left or the right side with target - root->val.
---
Write this function:

```cpp
bool hasPath(TreeNode* root, int target)
```

Is there a path from the root down to a **leaf** whose values add up to `target`? An empty tree has no path.
