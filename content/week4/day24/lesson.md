---
title: unordered_set
topic: Have I seen this?
practice: Intersection of Two Arrays | https://leetcode.com/problems/intersection-of-two-arrays/
practice: Happy Number | https://leetcode.com/problems/happy-number/
---
An `unordered_set` holds keys without values. It answers one question very fast: **is this in here?**

```cpp
#include <unordered_set>
unordered_set<int> s;
s.insert(5);
s.insert(5);          // no effect: already there
s.size();             // 1
s.count(5);           // 1 if present, 0 if not
s.erase(5);
unordered_set<int> t(v.begin(), v.end());   // from a vector
```

Each value is stored once, so building a set from a vector also removes the duplicates.

## Worked example

Return the first value that appears for the second time.

```cpp
int firstEcho(const vector<int>& nums) {
    unordered_set<int> seen;
    for (int x : nums) {
        if (seen.count(x)) return x;
        seen.insert(x);
    }
    return -1;
}
```

`insert` also reports whether the value was new, so you can write `if (!seen.insert(x).second) return x;`. Both versions are fine. Use the one you can read at once.

## Set or map?

- Only need "is it there?": use a set.
- Need a count, an index or anything else about it: use a map.

## Spotting a cycle

If a process repeats a state, it will repeat forever. Store each state in a set and stop when one comes back. That works for number games, robot moves and much more.

## Inside

An `unordered_set` is an `unordered_map` without values. It has the same buckets, the same O(1) on average, and the same rule: the order of a loop over it is not defined.

There is also `set` from `<set>`. It keeps its values **sorted**, and each operation takes O(log n):

```cpp
set<int> s = {30, 10, 20};
cout << *s.begin();              // 10: the smallest
cout << *s.rbegin();             // 30: the largest
auto it = s.lower_bound(15);     // points to 20: the first value >= 15
```

Use `set` when you need the smallest, the largest or the next value. Otherwise use `unordered_set`.

## Common operations

```cpp
int countShared(const vector<int>& a, const vector<int>& b) {
    unordered_set<int> inA(a.begin(), a.end());
    unordered_set<int> done;
    for (int x : b) {
        if (inA.count(x)) done.insert(x);     // each value only once
    }
    return done.size();
}
```

Here you see all the typical steps: build one set, walk over the other data, and collect in a second set, so that repeated values count once.

- In both: walk over one and keep what is in the other.
- In at least one: put everything into the same set.
- Only in the first: walk over the first and keep what is **not** in the other.

## Is everything different?

You can answer that in one line. If a set built from the data is smaller than the data, something was there twice:

```cpp
bool allDifferent(const vector<int>& v) {
    return unordered_set<int>(v.begin(), v.end()).size() == v.size();
}
```

The version with an early `return` can stop at the first repeat. In the worst case both are O(n).

## Set or sorting?

Sorting also brings equal values together. It costs O(n log n) time and almost no extra memory, while the set costs O(n) time and O(n) memory. Sorting also destroys the original order. Being able to name both ways and compare them is worth points in an interview.

## Why must a cycle appear?

Suppose a process always computes the next number from the current one, and there are only 100 possible numbers. After 101 steps, at least one number must have appeared twice. From there on, everything repeats exactly, because the same number always has the same successor. So you never have to guess "it has been running long enough". The set tells you for certain.
