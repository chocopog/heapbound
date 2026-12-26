---
title: Sliding window, fixed size
topic: Add one, drop one
practice: Maximum Average Subarray I | https://leetcode.com/problems/maximum-average-subarray-i/
practice: Substrings of Size Three with Distinct Characters | https://leetcode.com/problems/substrings-of-size-three-with-distinct-characters/
---
A **window** is a stretch of neighbours. Suppose you want the largest sum of `k` neighbours. Adding up each stretch again costs O(n·k). But two windows next to each other differ in only two elements: one leaves on the left and one enters on the right.

## Worked example

```cpp
int bestSum(const vector<int>& nums, int k) {
    int sum = 0;
    for (int i = 0; i < k; i++) sum += nums[i];   // first window
    int best = sum;
    for (int i = k; i < (int)nums.size(); i++) {
        sum += nums[i];         // enters
        sum -= nums[i - k];     // leaves
        best = max(best, sum);
    }
    return best;
}
```

For `2 1 5 1 3` and `k = 3`, the sums are 8, then 8 + 1 − 2 = 7, then 7 + 3 − 1 = 9.

**Which one leaves?** If `i` has just entered, the window covers `i - k + 1` to `i`. So `i - k` is out. Check it with small numbers whenever you are unsure.

## Three questions

1. What do I need to know about the window? A sum, a count, a map of letters.
2. How does it change when an element enters?
3. How does it change when an element leaves?

If you can answer 2 and 3 in O(1), the whole thing is O(n).

## Do not lose the first window

The first window is a special case: there is nothing to remove yet. You can build it separately, as above, or put everything into one loop:

```cpp
int bestSumOneLoop(const vector<int>& nums, int k) {
    int sum = 0, best = INT_MIN;
    for (int i = 0; i < (int)nums.size(); i++) {
        sum += nums[i];                          // enters
        if (i >= k) sum -= nums[i - k];          // leaves
        if (i >= k - 1) best = max(best, sum);   // the window is full
    }
    return best;
}
```

Look at the two conditions. The first element leaves at `i == k`, and the first complete window exists at `i == k - 1`. Mixing these up is the typical off-by-one mistake here.

`INT_MIN` from `<climits>` is the smallest `int`. If you start with `best = 0`, you get a wrong result when all sums are negative.

## How many windows are there?

With `n` elements there are `n - k + 1` windows. For `n = 5` and `k = 3` that makes three. If `k > n` there is none, so check that case first.

## Windows with counts

The window can hold more than a sum. With a map of counts, an element enters with `++` and leaves with `--`:

```cpp
int mostDifferent(const vector<int>& nums, int k) {
    unordered_map<int, int> count;
    size_t best = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        count[nums[i]]++;
        if (i >= k) {
            int out = nums[i - k];
            if (--count[out] == 0) count.erase(out);   // really gone
        }
        best = max(best, count.size());
    }
    return best;
}
```

The `erase` is important. A key with the value 0 is still a key, and `size()` would count it.

## Comparing windows

If you want to compare a window with a pattern, you can compare whole count vectors: `if (window == wanted)`. For 26 letters that is 26 steps per window, a constant. So the whole thing stays O(n).

## What does not work so easily

For the **largest value** in a window, question 3 is hard. If the maximum leaves, you do not know the second largest. A plain variable is not enough here. The solution is a `deque` that works like the waiting stack from day 27. That one is a famous hard problem, so you do not need it now. But notice how the three questions told you at once where the difficulty is.

## Use the difference, not the sum

Division costs accuracy. If you are asked for the best **average**, compare the sums, because `k` is always the same. Divide once, at the very end.
