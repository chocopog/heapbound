---
title: Searching for the answer
topic: Guess, check, halve
practice: Koko Eating Bananas | https://leetcode.com/problems/koko-eating-bananas/
practice: Arranging Coins | https://leetcode.com/problems/arranging-coins/
---
Some problems have no sorted vector, but their **answers** are sorted. "What is the slowest reading speed that finishes the books in time?" If speed 5 is enough, 6 is enough too. So the speeds look like `no no no yes yes yes`, and you are looking for the first yes.

## The recipe

1. Write a function `bool enough(int guess)`. It is usually a simple loop.
2. Find a smallest and a largest sensible guess.
3. Search for the first yes, exactly like yesterday.

## Worked example

`pages[i]` are the pages of chapter `i`. Every day you read one chapter only, at most `speed` pages of it. A long chapter takes several days. What is the lowest speed that finishes within `days` days?

```cpp
int daysNeeded(const vector<int>& pages, int speed) {
    int days = 0;
    for (int p : pages) days += (p + speed - 1) / speed;  // round up
    return days;
}

int lowestSpeed(const vector<int>& pages, int days) {
    int low = 1;
    int high = *max_element(pages.begin(), pages.end());
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (daysNeeded(pages, mid) <= days) high = mid;
        else low = mid + 1;
    }
    return low;
}
```

`(p + speed - 1) / speed` divides and rounds **up**. It is worth memorising.

## The signal words

"The smallest speed / size / capacity so that ..." or "the largest ... so that ...". If checking a guess is easy and finding the answer directly is hard, search for it.

## Following the example

`pages = 30 11 23` with `days = 5`:

| low | high | mid | days needed | enough? |
|---|---|---|---|---|
| 1 | 30 | 15 | 2 + 1 + 2 = 5 | yes: high = 15 |
| 1 | 15 | 8 | 4 + 2 + 3 = 9 | no: low = 9 |
| 9 | 15 | 12 | 3 + 1 + 2 = 6 | no: low = 13 |
| 13 | 15 | 14 | 3 + 1 + 2 = 6 | no: low = 15 |

The answer is 15. Trying every speed would take up to 30 checks, and here it took four.

## What does it cost?

One check walks over all the values: O(n). The number of checks is log(size of the range). Together that is O(n · log(range)). Even with a range up to a billion, there are only 30 checks. That is why you can be generous with the limits. **Better a range that is too large than one that misses the answer.**

## Choosing the limits

- `low`: the smallest guess that makes sense at all. With speeds this is 1, because 0 would divide by zero.
- `high`: a guess that is **certainly** enough. With the largest chapter as the speed, each chapter takes one day.

Ask about the smallest answer as well. If something has to be carried in one piece, the capacity must be at least as large as the heaviest piece. Then `low` is not 1.

## Rounding up

How many boxes for `p` things, if each box holds `s`? In whole numbers, `(p + s - 1) / s`. For `p = 10` and `s = 4` that is `13 / 4 = 3`. If it divides evenly, as with `8` and `4`, you get `11 / 4 = 2`, which is also right.

`ceil(p / s)` is a trap: `p / s` has already been rounded down before `ceil` sees it.

## The largest answer

If you need the **largest** guess that still works, the answers look like `yes yes yes no no`. The easiest way is to find the first **no** with the pattern you know, and subtract 1:

```cpp
// The largest side of a square table with at most `tiles` tiles.
int largestSquare(int tiles) {
    int low = 1, high = tiles + 1;                     // first no
    while (low < high) {
        int mid = low + (high - low) / 2;
        if ((long long)mid * mid > tiles) high = mid;  // a no
        else low = mid + 1;
    }
    return low - 1;                                    // last yes
}
```

There is also a version with `low = mid` that rounds up when it computes `mid`. It is easy to get wrong. One pattern that you really know is better than two that you half know.

## How to recognise it

1. The answer is a whole number from a known range.
2. You can check one guess with a simple loop.
3. If a guess works, all larger ones work too (or all smaller ones).

The third point is the important one. Say the reason in one sentence: "Reading faster never takes more days."
