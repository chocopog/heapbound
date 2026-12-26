---
title: Linked lists: slow and fast
topic: Two speeds, cycles, distance
practice: Linked List Cycle | https://leetcode.com/problems/linked-list-cycle/
practice: Palindrome Linked List | https://leetcode.com/problems/palindrome-linked-list/
practice: Remove Nth Node From End of List | https://leetcode.com/problems/remove-nth-node-from-end-of-list/
---
A list does not tell you its length or its middle. Two pointers find both in a single walk.

## Two speeds

`slow` takes one step, and `fast` takes two. When `fast` reaches the end, `slow` is in the middle.

```cpp
ListNode* middle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
```

With 5 nodes you get the third. With 4 nodes you get the third as well, the second of the two middle ones. Both conditions are needed: `fast` can land on null or on the last node.

## Is there a cycle?

If the last node points back into the list, a normal walk never ends. Let slow and fast run. Without a cycle, `fast` reaches null. With a cycle, both end up inside it, and the gap shrinks by one in every round, so they **must** meet. It needs no extra memory, unlike a set of visited nodes.

## A fixed distance

You want the `k`-th node from the end? Send `front` ahead by `k` steps. Then move both at the same speed. When `front` falls off the end, `back` is exactly `k` nodes before it.

## Put the pieces together

Harder list problems are usually these parts in a row: find the middle, reverse one half, then walk through both. Write each part as its own function.

## Following slow and fast

| round | slow (5 nodes) | fast | slow (4 nodes) | fast |
|---|---|---|---|---|
| start | 1 | 1 | 1 | 1 |
| 1 | 2 | 3 | 2 | 3 |
| 2 | 3 | 5 | 3 | null |

With five nodes, `fast` stands on the last node, so `fast->next` is null. With four, `fast` itself is null. That is why you need both conditions, and in this order. If `fast` is null, you must not even ask for `fast->next`.

## If you need the first middle

With an even number of nodes you sometimes want the **first** of the two middle ones, for example to cut the list there. Then let the loop stop one step earlier:

```cpp
ListNode* firstMiddle(ListNode* head) {
    if (head == nullptr) return nullptr;
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast->next != nullptr && fast->next->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
```

For four nodes this returns the second. Do not learn such details by heart. Try them with two and with three nodes on paper.

## Why must they meet?

Imagine two runners on a round track. In each round, the fast one gains exactly **one** step on the slow one. So the gap goes 5, 4, 3, 2, 1, 0. It cannot jump over 0, because it only shrinks by one at a time. After at most one lap of the slow one, they are at the same place.

Compare the **pointers**, `slow == fast`, and not the values. Two different nodes can hold the same value. And compare only **after** moving, because at the start both stand on the head anyway.

## Where does the cycle begin?

There is a surprising answer. When the two have met, put one of them back to the head. Now move both one step at a time. They meet again exactly at the beginning of the cycle. The reason is that the way from the head to the beginning is just as long as the way from the meeting point to the beginning, apart from complete laps.

## Counting the distance

The gap of `k` needs care. `front` starts at the head and takes `k` steps. If it becomes null during this time, the list is shorter than `k`. When `front` reaches null, `back` is on the `k`-th node from the end.

If you want to **remove** that node, you need the one before it. So use a gap of one more, or start both at a dummy node in front of the head. With the dummy, removing the head is no longer a special case.

## One walk or two?

You could simply count the nodes first and then walk to the right place. That is also O(n), and often easier to read. "In a single walk" is mostly an extra challenge from the interviewer. Say the simple version first, and then the improvement.

## The parts you now have

- length, last node, search
- reverse
- find the middle
- detect a cycle
- merge, remove, insert, with a dummy

Nearly every list problem is made from these. Test each part on its own before you put them together.
