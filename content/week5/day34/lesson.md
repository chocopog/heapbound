---
title: Sliding window that stretches
topic: Grow right, shrink left
practice: Longest Substring Without Repeating Characters | https://leetcode.com/problems/longest-substring-without-repeating-characters/
practice: Minimum Size Subarray Sum | https://leetcode.com/problems/minimum-size-subarray-sum/
---
Often the size is the question: "What is the **longest** stretch that follows a rule?" Now the window breathes. The right side grows by one in each round. When the rule breaks, the left side shrinks until it holds again.

## Worked example

All values are positive. How long is the longest stretch with a sum of at most `limit`?

```cpp
int longest(const vector<int>& nums, int limit) {
    int left = 0, sum = 0, best = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];              // grow
        while (sum > limit) {            // rule broken
            sum -= nums[left];           // shrink
            left++;
        }
        best = max(best, right - left + 1);
    }
    return best;
}
```

`right - left + 1` is the size of the window. When `left` is one past `right`, the size is 0 and the window is empty.

There is a `while` inside the `for`, but `left` only ever moves forward, at most `n` times in total. So it is O(n).

## Longest or shortest?

- **Longest** stretch that is fine: shrink while it is **broken**, and measure after the shrinking.
- **Shortest** stretch that is enough: shrink while it is still **enough**, and measure inside the loop, before each shrink.

It works if growing can only push the rule in one direction. With negative numbers, a sum does not behave like that.

## Watch it breathe

`2 1 5 1 1` with `limit = 7`:

| right | sum after growing | shrinking | window | best |
|---|---|---|---|---|
| 0 | 2 | | 2 | 1 |
| 1 | 3 | | 2 1 | 2 |
| 2 | 8 | drop 2 → 6 | 1 5 | 2 |
| 3 | 7 | | 1 5 1 | 3 |
| 4 | 8 | drop 1 → 7 | 5 1 1 | 3 |

## The skeleton

```
for each right:
    take in nums[right]
    while the window breaks the rule:
        throw out nums[left], left++
    the window is fine now: measure it
```

Only three things change from task to task: what you remember about the window, when the rule is broken, and what you measure.

## Why are no solutions missed?

For each `right`, the loop finds the **longest** valid window that ends there. Every stretch ends somewhere, so the best one is among them. And `left` never has to go back: if the window from `left` to `right` is already broken, it is certainly broken when it also contains `right + 1`.

This argument needs the condition from the end of the last section. **A part of a valid window must be valid too.** Check it before you start:

- "Sum at most 7", with positive values: yes.
- "At most three vowels": yes.
- "Sum exactly 7", with negative values: no. Week 6 has another tool for that.

## An example for shortest

The shortest stretch that contains at least `k` even numbers:

```cpp
int shortestWithEvens(const vector<int>& nums, int k) {
    int left = 0, evens = 0, best = -1;            // -1: none found
    for (int right = 0; right < (int)nums.size(); right++) {
        if (nums[right] % 2 == 0) evens++;
        while (evens >= k) {                       // enough: try to get shorter
            int length = right - left + 1;
            if (best == -1 || length < best) best = length;
            if (nums[left] % 2 == 0) evens--;
            left++;
        }
    }
    return best;
}
```

This expects `k` to be at least 1. Note where `best` is updated: **inside** the `while`, before the element leaves. For the longest stretch it was after the `while`.

## Counting stretches

If the question is "how many stretches are valid?", there is a nice trick. For each `right`, exactly `right - left + 1` valid stretches end there: one for each possible start from `left` to `right`. Add up these numbers.

## Common mistakes

- `if` instead of `while` when shrinking. One step is not always enough.
- Moving `left` but forgetting to update the sum or the count.
- Measuring the longest window before it has been repaired.
