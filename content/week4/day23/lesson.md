---
title: unordered_map: remembering
topic: Look back in one step
practice: Two Sum | https://leetcode.com/problems/two-sum/
practice: Isomorphic Strings | https://leetcode.com/problems/isomorphic-strings/
practice: Contains Duplicate II | https://leetcode.com/problems/contains-duplicate-ii/
---
A map can also remember **where** or **when** you saw something. That turns "search everything before me" into a single lookup.

## Worked example

How far apart are the two closest equal values? Return `-1` if no value repeats.

The slow way compares every pair: O(n²). Instead, walk once and remember the last index of each value.

```cpp
int closestRepeat(const vector<int>& nums) {
    unordered_map<int, int> last;       // value -> last index
    int best = -1;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (last.count(nums[i])) {
            int distance = i - last[nums[i]];
            if (best == -1 || distance < best) best = distance;
        }
        last[nums[i]] = i;              // remember for later
    }
    return best;
}
```

## The question to ask

Stand at element `x` and ask: **which earlier element would I need?** Then store earlier elements so that you can find exactly that one.

- Two values that add up to `target`: you need `target - x`.
- Two values with a difference of `k`: you need `x - k` or `x + k`.
- The same value as before: you need `x`.

## Order matters

**Look first, then store.** If you store `x` before looking, an element can match itself. With `target = 6` and a single `3`, you would wrongly find `3 + 3`.

## From O(n²) to O(n)

Look at what the slow version does again and again: for each element, it searches through everything before it. The map replaces this search with one lookup. You pay with **memory**, up to one entry per element. This trade of memory for time is the most common trick in the whole course.

## Following the example

For `5 2 5 5`:

| i | value | last index before | distance | best | stored |
|---|---|---|---|---|---|
| 0 | 5 | none | | -1 | 5 → 0 |
| 1 | 2 | none | | -1 | 2 → 1 |
| 2 | 5 | 0 | 2 | 2 | 5 → 2 |
| 3 | 5 | 2 | 1 | 1 | 5 → 3 |

Why is it enough to remember only the **last** index? Because for any later element, the most recent match is the closest one. An older one can never win.

## What should the value be?

The key is what you search for, and the value is what you want to know when you find it.

| Question | Key | Value |
|---|---|---|
| How far away is the last equal one? | the element | its last index |
| How long is the longest stretch between equals? | the element | its **first** index |
| Which partner belongs to it? | the element | the partner |
| How often so far? | the element | a count |

For the first index, you must not overwrite: `if (!first.count(x)) first[x] = i;`. The method `first.emplace(x, i)` does exactly that, because it changes nothing if the key exists.

## Do both directions match?

Sometimes two things must belong to each other **one to one**, such as people and lockers. One map from person to locker is not enough: two people could have the same locker without anybody noticing. You need a check in the other direction as well.

```cpp
bool oneOwnerEach(const vector<pair<string, int>>& people) {
    unordered_map<int, string> owner;          // locker -> person
    for (const auto& [name, locker] : people) {
        auto it = owner.find(locker);
        if (it != owner.end() && it->second != name) return false;
        owner[locker] = name;
    }
    return true;
}
```

## Common mistakes

- Using `last[x]` to test whether `x` exists. A missing key gives 0, and 0 is a real index.
- Storing before looking.
- Sorting first and then returning indexes. After the sort, the old indexes are gone.
