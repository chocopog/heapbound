---
title: vector, the growing array
topic: push_back, size, range-for
practice: Build Array from Permutation | https://leetcode.com/problems/build-array-from-permutation/
practice: Shuffle the Array | https://leetcode.com/problems/shuffle-the-array/
---
A `vector` is an array that knows its size and can grow. Nearly every LeetCode problem hands you one.

```cpp
#include <vector>
vector<int> v;             // empty
vector<int> w(5, 0);       // five zeros
vector<int> x = {4, 8, 15};
v.push_back(7);            // add at the end
x.back();                  // 15
x.pop_back();              // remove the last
x.size();                  // 2
```

Indexes work as in an array, and so do the bugs: the last valid index is `size() - 1`.

## Worked example

Return only the positive values.

```cpp
vector<int> positives(const vector<int>& nums) {
    vector<int> result;
    for (int x : nums) {
        if (x > 0) result.push_back(x);
    }
    return result;
}
```

This **filter** shape comes back all the time: start empty, loop, keep some, return.

Pass a vector as `const vector<int>&` when you only read it. Without the `&`, every call copies all of it.

## The size trap

`size()` returns an **unsigned** number, which cannot go below zero. For an empty vector, `v.size() - 1` is not `-1` but a gigantic number. So:

- Write `i + 1 < v.size()` instead of `i < v.size() - 1`.
- Or store the size first: `int n = v.size();` and use `n` everywhere.

## How it grows

A vector keeps its values in one row on the heap. It has a **size**, the number of values, and a **capacity**, the number of places it has reserved. If you `push_back` when it is full, it does this:

1. Reserve a larger row, usually 1.5 or 2 times as long.
2. Move all the values over.
3. Give the old row back.

That sounds expensive, but it happens more and more rarely. On average, one `push_back` costs O(1): the same few steps, however long the vector is.

This has two consequences:

- If you know the final size, `v.reserve(n)` avoids all the moving.
- After a `push_back`, references and pointers to elements may point to the **old** row. Do not keep them.

`reserve` changes only the capacity. `resize(n)` really changes the size and fills up with zeros. After `v.reserve(10)` on an empty vector, `v[0]` is still a bug.

## More tools

```cpp
vector<int> v = {4, 8, 15};
v.front();                       // 4
v.empty();                       // false
v[1] = 9;                        // change
v.at(1);                         // like v[1], but checks the index
v.insert(v.begin(), 1);          // 1 4 9 15: everything moves
v.erase(v.begin() + 2);          // 1 4 15
v.clear();                       // empty
vector<int> w = {1, 2};
vector<int> copy = w;            // a real copy of everything
if (copy == w) cout << "equal";  // compares all values
```

Working at the **end** is cheap. `insert` and `erase` at the front have to move all the other elements, which takes O(n). Inside a loop that quickly becomes slow.

## Which loop?

```cpp
vector<string> names = {"Mia", "Bo"};
for (const string& name : names) cout << name;     // read, no copies
for (string& name : names) name += "!";            // change
for (size_t i = 0; i < names.size(); i++) {        // when you need the index
    cout << i << ": " << names[i] << "\n";
}
```

Never add or remove elements inside a range-for over the same vector. It keeps old positions, and those may be wrong afterwards.

## vector<...> of anything

The `<int>` says what is inside. `vector<string>`, `vector<double>` and even `vector<vector<int>>` work in the same way. Classes with such a `<...>` are called **templates**: one plan for many types.

## Build or change?

If the result has a different length, start with an empty vector and `push_back`. If it has the same length, create it with the right size at once and use indexes:

```cpp
vector<int> doubled(const vector<int>& nums) {
    vector<int> result(nums.size());
    for (size_t i = 0; i < nums.size(); i++) result[i] = nums[i] * 2;
    return result;
}
```

A popular mistake is to do both. `vector<int> result(5);` followed by `push_back` gives you five zeros first, and your values after them.
