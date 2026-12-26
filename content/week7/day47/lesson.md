---
title: Trees
topic: Recursion on both sides, level by level
practice: Maximum Depth of Binary Tree | https://leetcode.com/problems/maximum-depth-of-binary-tree/
practice: Invert Binary Tree | https://leetcode.com/problems/invert-binary-tree/
practice: Same Tree | https://leetcode.com/problems/same-tree/
practice: Symmetric Tree | https://leetcode.com/problems/symmetric-tree/
---
In a binary tree each node has up to two children. The top node is the **root**, and a node without children is a **leaf**.

```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};
```

A tree is a root with two smaller trees below it. So recursion fits perfectly, and most solutions have the same shape:

1. Empty tree? Return the simple answer.
2. Ask the left side. Ask the right side.
3. Combine the answers.

## Worked example

```cpp
int depth(TreeNode* root) {
    if (root == nullptr) return 0;
    int left = depth(root->left);
    int right = depth(root->right);
    return 1 + max(left, right);
}
```

Trust the call: if both sides report the right depth, this node only adds itself.

The null check comes first, always. That way you never have to check the children before you call.

## Level by level

To visit a tree row by row, use a queue:

```cpp
queue<TreeNode*> q;
q.push(root);                      // only if it is not null
while (!q.empty()) {
    int size = q.size();           // nodes in this row
    for (int i = 0; i < size; i++) {
        TreeNode* node = q.front();
        q.pop();
        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }
}
```

`TreeNode` is already defined in the exercises. The input is written row by row, with `#` for a missing child: `3 9 20 # # 15 7`.

## Words you should know

- **Depth** of a node: how many steps it is from the root. **Height** of a tree: the longest way down to a leaf.
- **Balanced:** the left and right sides are about equally high. Then a tree with a million nodes has a height of only about 20.
- **Subtree:** a node with everything below it. It is a complete tree by itself.

## Three orders

A recursion visits every node. The only question is **when** you deal with the node itself:

| Name | Order | Good for |
|---|---|---|
| preorder | node, left, right | copying, passing something down |
| inorder | left, node, right | sorted output of a search tree |
| postorder | left, right, node | when you need the children's answers first |

```cpp
void inorder(TreeNode* root, vector<int>& out) {
    if (root == nullptr) return;
    inorder(root->left, out);
    out.push_back(root->val);
    inorder(root->right, out);
}
```

`depth` from the example is postorder: first ask both sides, then compute. All of these go into the depth first, so they are called **DFS**, depth-first search. The version with the queue is **BFS**, breadth-first search.

## Information goes down or up

Ask yourself which way the information flows:

- **Up:** the children report something, and the node combines it. It is the **return value**: height, sum, number of nodes.
- **Down:** the parent tells its children something. It is a **parameter**: the depth so far, or a limit that must be respected.

```cpp
int deepest(TreeNode* root, int level) {     // level goes down, the result goes up
    if (root == nullptr) return level;
    return max(deepest(root->left, level + 1), deepest(root->right, level + 1));
}
```

## Null or leaf?

Usually, null is the best base case. But sometimes a task speaks about **leaves**, and then null is not enough. A node with only one child is not a leaf, although one of its sides is null. Check for a leaf with `!node->left && !node->right`.

This difference is the most common mistake in tree problems. Always test with a tree in which a node has just **one** child.

## Search trees

In a **binary search tree** (BST), everything on the left of a node is smaller, and everything on the right is larger. So you can search as in a sorted vector:

```cpp
bool contains(TreeNode* root, int x) {
    while (root != nullptr) {
        if (root->val == x) return true;
        root = x < root->val ? root->left : root->right;
    }
    return false;
}
```

In a balanced tree, this takes O(log n). `set` and `map` usually work with such trees inside. That is why they are sorted, and why they need O(log n). If you put sorted values one after another into a simple search tree, it degenerates into a list, and searching takes O(n). The library avoids this by rebalancing.

A tree is a search tree only if the rule holds for the **whole** subtree, not just for the direct children. This is a popular trap.

## What does it cost?

Every node is visited once: O(n) time. Recursion needs a place on the call stack for each level, so O(height) memory. BFS needs room for the widest row.

## Who deletes the tree?

A tree that was made with `new` is cleaned up in postorder: first the children, then the node. The other way round, you would lose the way to the children. In modern code, each node owns its children with `unique_ptr<Node> left, right;`, and everything disappears by itself.
