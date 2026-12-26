---
title: Binary search
topic: Halve the search space
practice: Binary Search | https://leetcode.com/problems/binary-search/
practice: Guess Number Higher or Lower | https://leetcode.com/problems/guess-number-higher-or-lower/
practice: Valid Perfect Square | https://leetcode.com/problems/valid-perfect-square/
---
In a sorted vector you never have to look at everything. Look at the middle: if the value is too small, the whole left half is too small as well. Throw it away and repeat.

A million elements take about 20 looks. That is **O(log n)**.

## Worked example

```cpp
int search(const vector<int>& nums, int target) {
    int low = 0, high = (int)nums.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] == target) return mid;
        if (nums[mid] < target) low = mid + 1;   // drop mid too
        else high = mid - 1;
    }
    return -1;
}
```

## The promise

Everything between `low` and `high`, **both included**, could still be the target. Every line follows from that:

- `low <= high`: with `low == high` there is still one element to check.
- `mid + 1` and `mid - 1`: you have looked at `mid`, so it is out. If you write `low = mid`, the loop can hang forever.
- When the loop ends, the range is empty, so the target is not there.

`low + (high - low) / 2` is the middle without the risk that `low + high` grows too big for an `int`.

## Test these by hand

Most mistakes show up with tiny inputs: an empty vector, one element, two elements, and a target smaller or larger than everything.

## Following the example

Search for 15 in `1 3 7 9 15 20 31`:

| low | high | mid | value | decision |
|---|---|---|---|---|
| 0 | 6 | 3 | 9 | too small: low = 4 |
| 4 | 6 | 5 | 20 | too large: high = 4 |
| 4 | 4 | 4 | 15 | found |

And if you search for 16, the last line has 15, which is too small. `low` becomes 5, so `low > high`. The range is empty, and the result is `-1`.

## How often can you halve?

| Elements | Looks at most |
|---|---|
| 7 | 3 |
| 1,000 | 10 |
| 1,000,000 | 20 |
| 1,000,000,000 | 30 |

Twice as much data costs only **one** more look. That is what O(log n) means. It makes binary search one of the strongest ideas in computer science.

## Is it worth sorting first?

Sorting costs O(n log n), and one ordinary scan costs only O(n). For a single search, sorting is a waste. For thousands of searches in the same data, it pays off. A hash map would also work, but it cannot answer "what is the next larger value?".

## Why does it hang?

Take two elements, `low = 0` and `high = 1`. Then `mid = 0`, because the division rounds down. If you now write `low = mid`, nothing changes: `low` is still 0, and the loop runs forever.

So check for each branch: **does the range get smaller, even when there are only two elements left?** With `mid + 1` and `mid - 1` it always does.

## The data does not have to be numbers

You need only an order. Strings work in the same way, and so do structs that are sorted by one of their members:

```cpp
struct Player { string name; int score; };

bool isRegistered(const vector<Player>& byName, const string& name) {
    int low = 0, high = (int)byName.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (byName[mid].name == name) return true;
        if (byName[mid].name < name) low = mid + 1;
        else high = mid - 1;
    }
    return false;
}
```

`binary_search(v.begin(), v.end(), x)` from `<algorithm>` gives you the same yes or no. It does not tell you where.

## It does not even need a vector

"Guess my number between 1 and 100, and I say higher or lower" is a binary search too. There is no stored data at all, only a range and a hint about the direction. Keep that in mind, because in two days this idea becomes a tool of its own.

When you calculate with `mid`, think about its size. `mid * mid` no longer fits into an `int` from about 46,341 on. Use `long long` there.
