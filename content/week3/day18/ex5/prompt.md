---
title: Build a chain, take it apart
kind: write
hint: For build, remember the first node and the last node. For destroy, think about what you may still read after a delete.
hint: In destroy: while (first != nullptr) { Node* rest = first->next; delete first; first = rest; }
---
This struct is already defined. Do not define it again:

```cpp
struct Node {
    int value;
    Node* next;
};
```

Write two functions:

```cpp
Node* build(const vector<int>& nums)
void destroy(Node* first)
```

`build` makes one heap `Node` for each value. Each node points to the next one, and the last one points to `nullptr`. Return the first node, or `nullptr` for an empty vector. `destroy` deletes every node of such a chain. It must cope with `nullptr`.

You can create a node with `new Node{5, nullptr}`.
