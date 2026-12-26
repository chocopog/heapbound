---
title: Arrays
topic: Indexes, bounds, passing arrays
practice: Running Sum of 1d Array | https://leetcode.com/problems/running-sum-of-1d-array/
practice: Richest Customer Wealth | https://leetcode.com/problems/richest-customer-wealth/
---
An array is a row of equal boxes, numbered from `0`. With `n` boxes, the last index is `n - 1`. Reading `a[n]` is a bug even if the program seems to work.

When you pass an array to a function, the function gets the **address** of the first box, not a copy. Two things follow:

- Changes made inside the function are visible outside. Write `const` if you only read.
- The function cannot know the length, so you pass `n` as well.

## Worked example

At which index is the first `target`? Return `-1` if it is missing.

```cpp
int find(const int a[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (a[i] == target) return i;
    }
    return -1;
}
```

This is the **scan**: look at every box once. It uses the early return from day 3.

## Neighbours

To compare neighbours, look at `a[i]` and `a[i + 1]`. Now `i` has to stop earlier, at `i + 1 < n`. Always ask: **what is the largest index I touch, and is it below `n`?**

In the test input, an array is one line of numbers. An empty line means `n` is `0`, so check that your loop copes with it.

## Making arrays

```cpp
int a[5] = {4, 8, 15};     // the rest is 0: 4 8 15 0 0
int b[] = {1, 2, 3};       // the compiler counts: 3 boxes
int zeros[100] = {};       // all 0
int garbage[10];           // a local array without values: random content
```

The size must be known when you compile, and it never changes. You cannot copy an array with `=` or compare two of them with `==`. You have to do both in a loop. In three days you will meet `vector`, which can do all of this.

## Why does counting start at 0?

The boxes lie next to each other in memory. An `int` takes 4 bytes, so box `i` starts `4 * i` bytes after the first one. The index is the **distance from the start**, and the first box has distance 0. This is also why reaching any box takes the same time, no matter how long the array is.

It explains the bugs too. For `a[7]` in an array of 5, C++ simply computes the place and looks there. It does not check. You may read garbage, overwrite another variable, or crash. This is **undefined behaviour**: anything may happen, including "it seems to work". The tests here run with a guard that reports it.

## Three basic scans

Most array tasks are one of these, or a mixture:

- **Collect:** walk over everything and update a sum, a count or a best value.
- **Search:** stop at the first match.
- **Compare neighbours:** look at two boxes at a time.

For a best value, start with the **first element**, not with 0:

```cpp
int smallest(const int a[], int n) {
    int best = a[0];                 // needs n >= 1
    for (int i = 1; i < n; i++) {
        if (a[i] < best) best = a[i];
    }
    return best;
}
```

With `best = 0` at the start, the answer for `5 8 7` would be 0, a value that is not even in the array.

## Changing while you walk

If you move values inside the same array, ask before every write: **do I still need the value I am about to overwrite?** If you do, save it first, or walk in the other direction.

Take `1 2 3 4` and shift everything one place to the right. From the left, the 1 overwrites the 2 before you have moved it, and you end up with `1 1 1 1`. From the right, each value reaches its new place in time.

## Size of an array

Inside the block where the array was created, `std::size(a)` gives the number of boxes. Inside a function that received the array, this does not compile, because only an address has arrived there. That is why `n` always travels along.
