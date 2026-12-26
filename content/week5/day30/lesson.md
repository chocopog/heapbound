---
title: Two pointers, moving inwards
topic: Sorted data, pairs from both ends
practice: Two Sum II - Input Array Is Sorted | https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
practice: Squares of a Sorted Array | https://leetcode.com/problems/squares-of-a-sorted-array/
practice: Valid Palindrome | https://leetcode.com/problems/valid-palindrome/
---
You used two pointers already, when you reversed an array and checked a mirror word. Now they learn to **decide** which side moves.

**Task:** in a sorted vector, find two values with the sum `target`. Trying every pair is O(n²).

## Worked example

```cpp
bool hasPair(const vector<int>& nums, int target) {
    int left = 0, right = (int)nums.size() - 1;
    while (left < right) {
        int sum = nums[left] + nums[right];
        if (sum == target) return true;
        if (sum < target) left++;     // need more
        else right--;                 // need less
    }
    return false;
}
```

**Why may you skip pairs?** Suppose the sum is too small. `nums[right]` is the largest partner still available, so `nums[left]` is too small for everyone. You can drop it for good. Each step drops one value, so the whole search is O(n).

This works only because the data is **sorted**. If it is not, sort it first, or use a map.

## The skeleton to memorise

1. `left = 0`, `right = n - 1`.
2. Loop while `left < right`.
3. Look at both ends and decide which one can never help again.
4. Move that one.

If you cannot explain why the dropped value is useless, two pointers may be the wrong tool.

## Following the example

`1 3 4 6 9` with `target = 10`:

| left | right | sum | decision |
|---|---|---|---|
| 1 | 9 | 10 | found |

That was quick. With `target = 7`:

| left | right | sum | decision |
|---|---|---|---|
| 1 | 9 | 10 | too large: right moves |
| 1 | 6 | 7 | found |

And with `target = 8` it goes 10, 7, 9, 7. Then the pointers meet, and the answer is `false`.

## The proof in one picture

Think of all pairs as a table, with `left` as the row and `right` as the column. One comparison removes a **whole row or a whole column**: "with this left, no right fits any more". There are only `n` rows and `n` columns, so after at most `n` steps nothing is left. The slow way crosses out only one cell at a time.

## < or <= ?

- `left < right`: for **pairs**. When they meet, there is only one element left, and that is not a pair.
- `left <= right`: if the last single element must still be processed, for example when each element is written to a result.

Test it with one element and with two.

## Skipping things

Sometimes one side has to jump over elements that do not count. Then every inner loop needs the border check as well:

```cpp
int digitsAtBothEnds(const string& s) {
    int left = 0, right = (int)s.size() - 1, pairs = 0;
    while (left < right) {
        while (left < right && !isdigit(s[left])) left++;
        while (left < right && !isdigit(s[right])) right--;
        if (left < right) pairs++;
        left++;
        right--;
    }
    return pairs;
}
```

Without `left < right` in the inner loops, a text without digits would run over the edge.

## Map or two pointers?

| | Map | Two pointers |
|---|---|---|
| needs sorted data | no | yes |
| time | O(n) | O(n), plus O(n log n) if you must sort |
| extra memory | O(n) | O(1) |
| keeps the original indexes | yes | not after sorting |

If the data is already sorted, two pointers win. If you have to return the original indexes of unsorted data, take the map.

## The fairness question

In greedy problems with two ends, the argument often goes like this: "Look at the **most difficult** element. What is the best that can happen to it?" If even its best partner does not fit, it has to stay alone. If you can say that sentence for your problem, you have the solution.
