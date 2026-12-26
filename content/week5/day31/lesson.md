---
title: Two pointers, same direction
topic: Reader and writer, editing in place
practice: Remove Duplicates from Sorted Array | https://leetcode.com/problems/remove-duplicates-from-sorted-array/
practice: Move Zeroes | https://leetcode.com/problems/move-zeroes/
---
Some tasks forbid a second vector: "do it in place, with O(1) extra memory". Then let two pointers walk in the same direction.

- **read** visits every element.
- **write** marks the place for the next element you keep.

`write` never overtakes `read`, so you never overwrite something you have not read yet.

## Worked example

Keep only the even values, at the front, and return how many there are.

```cpp
int keepEven(vector<int>& nums) {
    int write = 0;
    for (int read = 0; read < (int)nums.size(); read++) {
        if (nums[read] % 2 == 0) {
            nums[write] = nums[read];
            write++;
        }
    }
    return write;       // also the number of kept elements
}
```

For `3 4 6 5 8`: 4 goes to place 0, 6 to place 1, and 8 to place 2. The result is `4 6 8`, followed by leftovers that nobody looks at.

It is the filter from day 8, except that the result lives in the same vector. Only the **keep rule** changes from task to task.

## Compare with what you kept

When you remove duplicates from sorted data, the previous element you care about is the **last one you wrote**: `nums[write - 1]`.

LeetCode usually asks you to return `write` and then checks only the first `write` elements. The tests here do the same.

## What is true all the time?

Two pointers are easy to write if you keep one sentence in your head:

> Everything **before** `write` is finished. Everything from `read` on has not been looked at yet.

What lies in between is garbage that you may overwrite. A sentence like this, true before and after every round, is called a **loop invariant**. If you are unsure about a line, ask whether the sentence is still true after it.

## Following the example

`3 4 6 5 8`, keeping the even values:

| read | value | keep? | vector afterwards | write |
|---|---|---|---|---|
| 0 | 3 | no | 3 4 6 5 8 | 0 |
| 1 | 4 | yes | **4** 4 6 5 8 | 1 |
| 2 | 6 | yes | **4 6** 6 5 8 | 2 |
| 3 | 5 | no | 4 6 6 5 8 | 2 |
| 4 | 8 | yes | **4 6 8** 5 8 | 3 |

The leftovers at the end are normal. If you own the vector and want them gone, call `nums.resize(write)`.

## Overwrite or swap?

- **Overwrite** (`nums[write] = nums[read]`) if the dropped values are not needed any more.
- **Swap** (`swap(nums[write], nums[read])`) if they must survive and only move to the back.

After swapping, all the original values are still there, only in another order. The kept ones stay in their old order, but the dropped ones may get mixed up. If those must keep their order too, you need a second vector or a different idea.

## Why not erase?

`erase` in a loop also works in place, but each call moves everything behind it. For 100,000 values that can be billions of moves. Reader and writer move each value at most once.

`std::remove`, from the lesson about iterators, is exactly this algorithm. Now you know what it does inside, and why it returns a new end instead of making the vector shorter.

## Three regions

The idea can be extended. For three groups, such as small, equal and large, you use three pointers and one sentence for each region:

```cpp
void threeGroups(vector<int>& v, int middle) {
    int low = 0, now = 0, high = (int)v.size() - 1;
    while (now <= high) {
        if (v[now] < middle) swap(v[low++], v[now++]);
        else if (v[now] > middle) swap(v[now], v[high--]);   // now stays!
        else now++;
    }
}
```

After a swap with the back, `now` must not move, because the value that has just arrived has not been checked. This is known as the Dutch national flag problem.
