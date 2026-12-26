---
title: Linked lists: walking
topic: Nodes, next, nullptr
practice: Convert Binary Number in a Linked List to Integer | https://leetcode.com/problems/convert-binary-number-in-a-linked-list-to-integer/
practice: Middle of the Linked List | https://leetcode.com/problems/middle-of-the-linked-list/
---
A linked list is a chain of nodes. Each node knows its value and where the next node is. The last one points to `nullptr`.

```cpp
struct ListNode {
    int val;
    ListNode* next;
};
```

You get only a pointer to the first node, the **head**. There is no size and no index. An empty list is `head == nullptr`.

`node->val` means `(*node).val`: follow the pointer, then take the member. Never do that with a null pointer.

## Worked example

```cpp
int length(ListNode* head) {
    int count = 0;
    for (ListNode* node = head; node != nullptr; node = node->next) {
        count++;
    }
    return count;
}
```

This is the loop for every walk: start at the head, stop at null, and step with `node = node->next`.

## What may I touch?

- You want to read `node->val`: `node` must not be null.
- You want to read `node->next->val`: neither `node` nor `node->next` may be null.

Check from left to right: `while (node && node->next)`. If `node` is null, C++ does not even look at the second part.

## Lists and recursion

A list is a node followed by a shorter list. So this works too: `return head ? 1 + length(head->next) : 0;`

**In these exercises** `ListNode` is already defined, as on LeetCode. Do not define it again. In the input, a list is a line such as `1 2 3`.

## You know this already

On day 18 you built a chain of nodes with `new` and took it apart again. A linked list is just that. If `node = node->next` feels strange, go back to day 17 and draw boxes and arrows once more. It is worth it: everything in the next three days builds on it.

## List or vector?

| | Vector | Linked list |
|---|---|---|
| reach element `i` | O(1) | O(i), step by step |
| insert at the front | O(n) | O(1) |
| insert after a known node | O(n) | O(1) |
| memory | one row | each node separate, plus a pointer |

In real programs the vector nearly always wins, because the processor reads neighbours in memory very fast. The standard library has `forward_list` and `list`, but they are rarely used. So why learn this? Because it is the best practice for pointers there is, because interviews love it, and because trees and graphs work in the same way.

## Following the walk

For `4 → 8 → 15`:

| node points to | count |
|---|---|
| 4 | 1 |
| 8 | 2 |
| 15 | 3 |
| nullptr | the loop ends |

The loop variable is a **copy** of the pointer. Moving `node` changes nothing in the list, and `head` still points to the start. `node->val = 0`, on the other hand, really changes the list.

## Two kinds of loop

```cpp
int lastValue(ListNode* head) {
    if (head == nullptr) return -1;
    ListNode* node = head;
    while (node->next != nullptr) node = node->next;   // stops ON the last node
    return node->val;
}
```

- `while (node != nullptr)` visits every node and ends **behind** the last one.
- `while (node->next != nullptr)` ends **on** the last one. It needs a list with at least one node.

Decide first where you want to stand at the end. Then the condition follows.

## Two lists at once

Give each list its own pointer. If both must be there, write `while (a && b)`. If you want to go on until both are finished, write `while (a || b)`, and then you have to check inside which of them still exists. After the loop, ask as you did in week 5: **what does it mean if one of them is not empty yet?**

## Common mistakes

- Reading `node->val` before checking `node`.
- Forgetting `node = node->next` in a `while` loop. Then it runs forever.
- Comparing `a == b` when you mean `a->val == b->val`. The first asks whether it is **the same node**, the second whether the values are equal.
- Losing the head because you used `head` itself for walking, and need it again later.
