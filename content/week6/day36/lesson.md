---
title: Prefix sums
topic: Answer range questions at once
practice: Range Sum Query - Immutable | https://leetcode.com/problems/range-sum-query-immutable/
practice: Find Pivot Index | https://leetcode.com/problems/find-pivot-index/
---
You get a vector and thousands of questions such as "what is the sum from index 2 to 5?". Adding up each time is slow. Do the adding once, in advance.

`prefix[i]` is the sum of the **first `i`** values. It has one more element than the input, and starts with 0.

| nums | | 3 | 1 | 4 | 2 |
|---|---|---|---|---|---|
| prefix | 0 | 3 | 4 | 8 | 10 |

The sum from index `l` to `r`, both included, is `prefix[r + 1] - prefix[l]`: everything up to and including `r`, minus everything before `l`.

## Worked example

```cpp
vector<int> buildPrefix(const vector<int>& nums) {
    vector<int> prefix(nums.size() + 1, 0);
    for (size_t i = 0; i < nums.size(); i++) {
        prefix[i + 1] = prefix[i] + nums[i];
    }
    return prefix;
}

int rangeSum(const vector<int>& prefix, int l, int r) {
    return prefix[r + 1] - prefix[l];
}
```

From index 1 to 3 above: `prefix[4] - prefix[1]` is `10 - 3 = 7`, and indeed `1 + 4 + 2 = 7`.

The extra 0 at the front looks odd, but it removes a special case: for `l = 0`, the formula simply works.

## Sometimes one number is enough

If you move from left to right anyway, a running sum replaces the whole prefix vector. And `total - left - nums[i]` is the sum to the right of `i`.

## Where does the formula come from?

`prefix[r + 1]` is the sum of all values up to and including index `r`. `prefix[l]` is the sum of everything before `l`. If you subtract, the common part disappears:

```
nums:      3   1   4   2
           └───┘               prefix[2] = 4
           └───────────────┘   prefix[4] = 10
                   └───────┘   10 - 4 = 6
```

It helps to think of the prefix values as standing **between** the elements. `prefix[i]` stands in front of element `i`. A stretch lies between two such places, and its sum is the difference.

## What does it cost?

| | Building | One question | 1000 values, 1000 questions |
|---|---|---|---|
| adding up each time | nothing | O(n) | up to 1,000,000 steps |
| prefix sums | O(n) | O(1) | about 2,000 steps |

This is called **preprocessing**: work once in advance, then answer cheaply. It is worth it as soon as there are many questions. If the values change between the questions, you have to build it again, and then the advantage is lost.

## It is not only for sums

You can count anything in this way. "How many vowels are between `l` and `r`?" is the same question, if a vowel counts as 1 and everything else as 0:

```cpp
vector<int> vowelPrefix(const string& s) {
    vector<int> prefix(s.size() + 1, 0);
    for (size_t i = 0; i < s.size(); i++) {
        bool vowel = string("aeiou").find(s[i]) != string::npos;
        prefix[i + 1] = prefix[i] + (vowel ? 1 : 0);
    }
    return prefix;
}
```

It works for everything you can **undo**: a sum with minus, a product with division (as long as there is no zero). It does not work for a maximum. If you know the largest value of the first ten and of the first five, you still do not know the largest of the last five.

## From both sides

What you cannot undo, you can collect from both sides. `left[i]` holds the result for everything before `i`, and `right[i]` for everything after it. Then you combine the two, without any subtraction. Remember this idea for tasks that say "everything except this element".

## Watch out for large sums

100,000 values of up to 100,000 each add up to 10 billion. That does not fit into an `int`. Use `vector<long long>` as soon as the limits in the text allow such sums.

## Ready-made

`partial_sum` from `<numeric>` builds the running sums, but **without** the 0 in front. If you use it, the index in the formula moves by one, so be careful.
