---
title: Prefix sums meet maps
topic: Counting stretches with a given sum
practice: Subarray Sum Equals K | https://leetcode.com/problems/subarray-sum-equals-k/
practice: Contiguous Array | https://leetcode.com/problems/contiguous-array/
---
**Task:** how many stretches of neighbours have the sum `k`? The values may be negative, so a sliding window does not work: growing it could lower the sum.

Combine two things you know. A stretch is the difference of two prefix sums:

`sum of the stretch = prefix now - prefix earlier`

You want that to equal `k`. So, standing at some point, you look for an **earlier prefix equal to `now - k`**. That is the question from day 23: which earlier thing do I need? A map answers it.

## Worked example

```cpp
int countStretches(const vector<int>& nums, int k) {
    unordered_map<int, int> seen;
    seen[0] = 1;                    // the empty prefix
    int now = 0, count = 0;
    for (int x : nums) {
        now += x;
        if (seen.count(now - k)) count += seen[now - k];
        seen[now]++;                // store after looking
    }
    return count;
}
```

For `1 2 3` and `k = 3`, the prefixes are 1, 3 and 6. At 3 we need 0, which is there, thanks to the first line. At 6 we need 3, also there. The answer is 2: `1 2` and `3`.

**Do not forget `seen[0] = 1`.** Without it you miss every stretch that starts at index 0.

## What to store

- Number of stretches: store how often each prefix appeared.
- Longest stretch: store the **first** index of each prefix, and never overwrite it.
- Does one exist? A set is enough.

## Following the example

`1 2 3 -3 3` with `k = 3`:

| x | now | need now - 3 | found | count | stored |
|---|---|---|---|---|---|
| | 0 | | | 0 | 0 once |
| 1 | 1 | -2 | 0 | 0 | 1 once |
| 2 | 3 | 0 | 1 | 1 | 3 once |
| 3 | 6 | 3 | 1 | 2 | 6 once |
| -3 | 3 | 0 | 1 | 3 | 3 twice |
| 3 | 6 | 3 | **2** | 5 | 6 twice |

Look at the last row. The prefix 3 has already appeared **twice**, so two stretches end here: `3 -3 3` and the single `3`. That is why we store how often, and not only whether.

## Why does the window fail here?

A sliding window needs to know which side to move. "The sum is too small, so take in more" is wrong if the next value is negative. The map does not decide anything. It simply remembers **all** the earlier prefixes.

| Values | Question | Tool |
|---|---|---|
| all positive | longest or shortest stretch | sliding window |
| any | stretches with exactly sum `k` | prefix sums and a map |
| any | sum from `l` to `r` | prefix sums |

## Turn the question into sums

Many tasks do not mention a sum at all. You bring it in yourself by giving each element a suitable number.

**Example:** `U` is a step up and `D` a step down. How often are you back at a height where you have been before? If `U` counts as +1 and `D` as -1, then the height is the prefix sum:

```cpp
int returns(const string& path) {
    unordered_set<int> heights = {0};
    int now = 0, count = 0;
    for (char c : path) {
        now += c == 'U' ? 1 : -1;
        if (!heights.insert(now).second) count++;
    }
    return count;
}
```

**Two equal prefixes mean: between them, everything cancelled out.** This one sentence solves a whole family of problems.

## Remainders

There is one more useful rule. If two prefixes have the same **remainder** when divided by `k`, then their difference is divisible by `k`. So the key does not have to be the prefix itself.

Be careful with negative numbers: in C++, `-3 % 5` is `-3`, not `2`. To bring the remainder into the range from 0 to `k - 1`, write `((x % k) + k) % k`.

## Common mistakes

- Storing before looking. With `k = 0`, every prefix would find itself.
- Forgetting the empty prefix. For the longest stretch, this means `first[0] = -1` if you store indexes, or `0` if you store lengths.
- Overwriting the first index although the longest stretch is wanted.
