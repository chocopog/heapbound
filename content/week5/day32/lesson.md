---
title: Two pointers, two sequences
topic: Walk through both at once
practice: Is Subsequence | https://leetcode.com/problems/is-subsequence/
practice: Merge Sorted Array | https://leetcode.com/problems/merge-sorted-array/
practice: Merge Strings Alternately | https://leetcode.com/problems/merge-strings-alternately/
---
With two sequences, give each one its own pointer. In every step, compare the two current elements and decide who moves.

## Worked example

Which values appear in both sorted vectors? Count repeats as often as both have them.

```cpp
vector<int> inBoth(const vector<int>& a, const vector<int>& b) {
    vector<int> result;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        if (a[i] == b[j]) {
            result.push_back(a[i]);
            i++;
            j++;
        } else if (a[i] < b[j]) {
            i++;            // a[i] is too small for the rest of b
        } else {
            j++;
        }
    }
    return result;
}
```

Every step moves at least one pointer, so this takes O(n + m) steps.

## The end of one sequence

The loop stops when **either** side runs out. Then ask what the leftovers mean:

- Common values: leftovers do not matter.
- Merging: leftovers must be added.
- Matching a pattern: leftovers in the pattern mean "no match".

## Filling from the back

If the result has to go into one of the inputs, start at the end, where the free space is. That way you never overwrite a value you still need. The sorted squares worked from the back too.

## Following the example

`a = 1 2 2 5` and `b = 2 2 2 5`:

| a[i] | b[j] | what happens |
|---|---|---|
| 1 | 2 | 1 is smaller: i moves |
| 2 | 2 | equal: take it, both move |
| 2 | 2 | equal: take it, both move |
| 5 | 2 | 2 is smaller: j moves |
| 5 | 5 | equal: take it, both move |

The result is `2 2 5`. The third 2 in `b` finds no partner any more.

Why may the smaller one be dropped? The other sequence only gets larger from here on. So the smaller value can never find a partner again.

## Merging, the full pattern

You have seen merging before. Here is its shape as a table of questions, which fits every task with two sequences:

1. **Both have something:** which one comes next?
2. **Only the first has something:** what happens to it?
3. **Only the second has something:** and to this one?

Write three loops, one after another. Trying to put everything into one loop with complicated conditions is how you read past the end.

## Does the order of the checks matter?

Yes. Always write `i < a.size() && a[i] == ...`, with the border first. C++ evaluates from left to right and stops as soon as the result is clear. In the other order, the program reads past the end **before** it checks.

## Merge sort in a nutshell

If merging two sorted halves takes O(n), you can sort like this: cut in half, sort each half in the same way, and merge.

```cpp
vector<int> mergeSort(const vector<int>& v) {
    if (v.size() <= 1) return v;
    auto middle = v.begin() + v.size() / 2;
    vector<int> left = mergeSort(vector<int>(v.begin(), middle));
    vector<int> right = mergeSort(vector<int>(middle, v.end()));
    vector<int> result;
    merge(left.begin(), left.end(), right.begin(), right.end(), back_inserter(result));
    return result;
}
```

You can halve `n` values only about log n times, and each level costs O(n) for merging. Together that is O(n log n). The function calls itself, which you will learn in week 7. Come back to this example then.

`merge` is ready-made in `<algorithm>`, and `back_inserter` turns every write into a `push_back`.

## One pointer that hurries

The sequences do not have to be sorted. Sometimes one pointer walks through everything, and the other moves only when it finds what it is waiting for. Then ask at the end: **did the waiting one get to its end?** That is the test for "everything was found in the right order".
