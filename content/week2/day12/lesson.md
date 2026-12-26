---
title: Iterators
topic: begin, end, and the algorithms that use them
practice: Remove Element | https://leetcode.com/problems/remove-element/
practice: Reverse Words in a String III | https://leetcode.com/problems/reverse-words-in-a-string-iii/
---
An iterator points at a position in a container, much like a pointer into an array. `*it` is the value there, and `++it` moves on by one.

- `v.begin()` points at the first element.
- `v.end()` points **one past the last**. It marks the end, so never write `*v.end()`.

A range is always "from here, up to but not including there". You use iterators mostly to talk to the ready-made functions in `<algorithm>`:

```cpp
reverse(v.begin(), v.end());
auto it = find(v.begin(), v.end(), 7);      // v.end() if missing
int n = count(v.begin(), v.end(), 7);
int big = *max_element(v.begin(), v.end()); // note the *
int i = it - v.begin();                     // iterator to index
```

`accumulate(v.begin(), v.end(), 0)` adds everything up. It lives in `<numeric>`.

## Worked example

Remove the first `x`, if there is one.

```cpp
void removeFirst(vector<int>& v, int x) {
    auto it = find(v.begin(), v.end(), x);
    if (it != v.end()) {      // check before using it
        v.erase(it);
    }
}
```

## Iterators go stale

`erase`, `insert` and `push_back` may move elements around. Afterwards, old iterators can point at nonsense. Get a new one, or use the iterator that `erase` returns: it points at the element after the removed one.

## Walking with an iterator

```cpp
vector<int> v = {4, 8, 15};
for (auto it = v.begin(); it != v.end(); ++it) {
    *it += 1;
}
```

A range-for is only a short way to write this loop. For a vector you can also calculate: `it + 2` is two places further on, and `b - a` is the distance between two iterators.

Why not simply use an index? Because some containers have none, such as the maps you will meet in week 4. An iterator works for **all** of them, and so do the functions in `<algorithm>`.

`rbegin()` and `rend()` walk backwards. `string(s.rbegin(), s.rend())` is a reversed copy of `s`.

## Part of a container

A range can start and end anywhere:

```cpp
vector<int> v = {5, 1, 4, 2, 3};
sort(v.begin() + 1, v.end());                      // 5 1 2 3 4
reverse(v.begin(), v.begin() + 2);                 // 1 5 2 3 4
vector<int> middle(v.begin() + 1, v.begin() + 4);  // 5 2 3
```

The end is never included, so the length is simply `end - begin`.

## More algorithms

```cpp
vector<int> v = {3, 1, 4, 1, 5};
bool any = any_of(v.begin(), v.end(), [](int x) { return x > 4; });
bool all = all_of(v.begin(), v.end(), [](int x) { return x > 0; });
int small = count_if(v.begin(), v.end(), [](int x) { return x < 4; });   // 3
fill(v.begin(), v.end(), 0);                                             // all 0
```

The part with `[](int x) { ... }` is a small function without a name. Tomorrow you will learn how it works.

## remove does not remove

`remove` from `<algorithm>` only moves the values you keep to the front. The size stays the same. It returns the new end, and `erase` then cuts off the rest:

```cpp
vector<int> v = {3, 1, 3, 2};
v.erase(remove(v.begin(), v.end(), 3), v.end());   // 1 2
```

This is the **erase-remove idiom**. Since C++20 there is a shorter form: `erase(v, 3);`. For a condition, use `erase_if(v, [](int x) { return x < 0; });`.

Compare the costs. If you remove `k` elements with `erase` one at a time, everything behind each of them moves every time, which can take O(n·k). The idiom needs a single walk: O(n).

## When do iterators go stale?

| Action on a vector | What becomes invalid |
|---|---|
| reading, or changing a value | nothing |
| `push_back` | everything, if the vector had to grow |
| `insert` | everything from that place on, or all of it if it had to grow |
| `erase` | everything from that place on |

An old iterator often still *seems* to work. That is why this bug is so nasty.

## Always check for end

Functions that search return `v.end()` if they find nothing. The same goes for `max_element` with an empty vector. So `*max_element(v.begin(), v.end())` is allowed only if you know that `v` is not empty.
