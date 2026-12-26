---
title: Linked lists: rewiring
topic: Reverse, remove, dummy node
practice: Reverse Linked List | https://leetcode.com/problems/reverse-linked-list/
practice: Merge Two Sorted Lists | https://leetcode.com/problems/merge-two-sorted-lists/
practice: Remove Linked List Elements | https://leetcode.com/problems/remove-linked-list-elements/
---
Changing a list means changing `next` pointers. The danger: once you overwrite a `next`, the rest of the list is lost, unless you **saved it first**.

## Worked example

Turn all arrows around.

```cpp
ListNode* reverseList(ListNode* head) {
    ListNode* previous = nullptr;
    ListNode* node = head;
    while (node != nullptr) {
        ListNode* rest = node->next;   // 1. save the rest
        node->next = previous;         // 2. turn the arrow
        previous = node;               // 3. move both on
        node = rest;
    }
    return previous;                   // the new head
}
```

Draw this once on paper with three nodes. It is one of the most common interview questions.

## The dummy node

Removing a node means that the node **before** it must skip it. The head has no node before it, so it would be a special case. Create one:

```cpp
ListNode dummy(0, head);       // stands in front of the head
ListNode* node = &dummy;
while (node->next != nullptr) {
    if (node->next->val == x) node->next = node->next->next;
    else node = node->next;
}
return dummy.next;             // the real head, maybe a new one
```

Notice that you always stand **one before** the node you look at.

A dummy also helps when you **build** a list: keep a `tail` pointer, start with `tail = &dummy`, attach with `tail->next = node`, and move on with `tail = tail->next`.

## Watch the arrows turn

`1 → 2 → 3`, at the start of each round:

| previous | node | what you get |
|---|---|---|
| null | 1 | null ← 1 &nbsp; 2 → 3 |
| 1 | 2 | null ← 1 ← 2 &nbsp; 3 |
| 2 | 3 | null ← 1 ← 2 ← 3 |
| 3 | null | done: return `previous` |

At any moment there are two lists: the part that is already reversed, starting at `previous`, and the rest, starting at `node`. If you return `head`, you get only the 1, because it is now the last node.

## Order of the steps

When you rewire, the order is everything. To insert a node `fresh` after `node`:

```cpp
void insertAfter(ListNode* node, ListNode* fresh) {
    fresh->next = node->next;    // 1. hold on to the rest
    node->next = fresh;          // 2. only then let go
}
```

The other way round, `fresh` would point to itself, and the rest of the list would be lost. The rule: **first connect the new thing, then cut the old thing.**

## Building with a tail

Here is the pattern with the dummy as a whole. It copies all the positive values into a new list:

```cpp
ListNode* positives(ListNode* head) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (ListNode* node = head; node != nullptr; node = node->next) {
        if (node->val > 0) {
            tail->next = new ListNode(node->val);
            tail = tail->next;
        }
    }
    return dummy.next;
}
```

Without the dummy, you would have to ask each time: "Is this the first one?" The dummy is an ordinary local object on the stack. It disappears by itself at the end, and only the list behind it remains.

If you reuse nodes instead of making new ones, check the end: does the last node still point to something old? Then set `tail->next = nullptr`.

## What about delete?

A node that you skip is still in memory. In a real program you would have to free it:

```cpp
void removeNext(ListNode* node) {
    ListNode* gone = node->next;
    if (gone == nullptr) return;
    node->next = gone->next;     // take it out of the chain
    delete gone;                 // then free it
}
```

On LeetCode and in these exercises nobody expects that, so leaks are not reported here. In an interview, one sentence is enough: "In real code I would delete this node, or let `unique_ptr` do it."

## Always test these four

- the empty list
- a single node
- the change happens at the **head**
- the change happens at the **last** node

If all four work, the middle nearly always works too.

## Draw it

Really do take a pencil. Draw three boxes, and cross out each arrow the moment your code overwrites it. When a box is left without an arrow pointing to it, you have found your bug.
