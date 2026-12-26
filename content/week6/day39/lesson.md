---
title: Finding the border
topic: First true, lower_bound
practice: Search Insert Position | https://leetcode.com/problems/search-insert-position/
practice: First Bad Version | https://leetcode.com/problems/first-bad-version/
practice: Find First and Last Position of Element in Sorted Array | https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
---
Often you are not looking for a value but for a **border**: the first element that is at least 10, or the first broken version. Ask each element a yes/no question. In sorted data the answers look like this:

`no no no yes yes yes`

You want the first **yes**.

## Worked example

Return the first index with `nums[i] >= target`. If there is none, return `n`.

```cpp
int firstAtLeast(const vector<int>& nums, int target) {
    int low = 0, high = nums.size();       // n is a possible answer
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (nums[mid] >= target) high = mid;   // yes: maybe this one
        else low = mid + 1;                    // no: must be later
    }
    return low;                            // low == high: the border
}
```

Compare it with yesterday. On a yes, `mid` stays in the range, because it could be the first one. So it is `high = mid`, and the loop stops when one candidate is left. There is no early return.

## Ready-made

```cpp
auto it = lower_bound(v.begin(), v.end(), x);  // first >= x
auto jt = upper_bound(v.begin(), v.end(), x);  // first >  x
int count = jt - it;                           // how many x
```

You can use these in real solutions. Write the loop yourself first, though: many problems ask a question that `lower_bound` does not know.

To find the **last** no, find the first yes and subtract 1.

## Following the example

The first value `>= 7` in `2 4 7 7 9`. Written as answers, this is `no no yes yes yes`:

| low | high | mid | answer | then |
|---|---|---|---|---|
| 0 | 5 | 2 | yes | high = 2 |
| 0 | 2 | 1 | no | low = 2 |
| 2 | 2 | | | the end: 2 |

Although it met a 7 at once, the search went on. It wanted the **first** one.

## The two versions next to each other

| | Find a value | Find the border |
|---|---|---|
| start | `high = n - 1` | `high = n` |
| loop | `low <= high` | `low < high` |
| too far right | `high = mid - 1` | `high = mid` |
| too far left | `low = mid + 1` | `low = mid + 1` |
| result | inside the loop, or `-1` | `low`, after the loop |

Learn each column as a whole. Most endless loops come from mixing the two.

## The promise of this version

> Everything before `low` is a **no**. Everything from `high` on is a **yes**.

At the start, both parts are empty, so the sentence is true. Each step keeps it true. When `low == high`, there is nothing unknown between them, and that is the border. If all answers are no, `low` ends up at `n`. **So always check `low < n` before you read `nums[low]`.**

## Sorted yes and no

The data itself does not have to be sorted. Only the **answers** must be: first all no, then all yes. This opens up a lot of new questions:

```cpp
// The first day on which the total rain has reached `goal`. The rain is never negative.
int dayReached(const vector<int>& totalRain, int goal) {
    int low = 0, high = totalRain.size();
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (totalRain[mid] >= goal) high = mid;
        else low = mid + 1;
    }
    return low;
}
```

Before you write any code, say your yes/no question out loud. Then ask: if the answer is yes here, is it also yes for everything to the right? If not, binary search does not work with this question.

## Using lower_bound

Both functions return an **iterator**:

```cpp
vector<int> v = {2, 4, 7, 7, 9};
auto it = lower_bound(v.begin(), v.end(), 5);
int index = it - v.begin();               // 2
if (it != v.end()) cout << *it;           // 7
bool there = it != v.end() && *it == 5;   // false
```

For a `set` or a `map`, use their own method, `s.lower_bound(x)`. The general function would have to walk step by step there, which takes O(n).
