---
title: Which pattern is it?
topic: Recognising the right tool
practice: Best Time to Buy and Sell Stock | https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
practice: Intersection of Two Arrays II | https://leetcode.com/problems/intersection-of-two-arrays-ii/
practice: Longest Harmonious Subsequence | https://leetcode.com/problems/longest-harmonious-subsequence/
---
You know enough tools. The hard part now is choosing one. Read the problem and look for signals.

| Signal in the text | Try first |
|---|---|
| "how often", "appears once" | map with counts |
| "have I seen", "duplicate" | set |
| "pair with sum", unsorted | map: what do I need? |
| "pair with sum", sorted | two pointers, inwards |
| "in place", "O(1) memory" | reader and writer |
| "longest stretch such that" | sliding window |
| "sum from l to r" | prefix sums |
| sorted, "O(log n)" | binary search |
| "smallest ... so that" | search for the answer |
| brackets, undo, "next greater" | stack |

## A plan for every new problem

1. **Say it in your own words.** What goes in, and what comes out?
2. **Solve one example by hand** and watch what you do.
3. **Name the slow way.** "Try every pair" is a fine start.
4. **What work is repeated?** Pick the tool that remembers it.
5. **Write comments first, then code.**
6. **Test** the empty case, one element, and equal elements.

## Worked example

"Return the first letter that appears twice." In my own words: walk from the left and stop at the first letter I have seen before. That is a set.

```cpp
char firstTwice(const string& s) {
    unordered_set<char> seen;
    for (char c : s)
        if (!seen.insert(c).second) return c;
    return '?';
}
```

If you are stuck for 15 minutes, take a hint. That is learning, not cheating.

## Read the limits first

The limits often tell you the pattern before you have understood the text:

- `n` up to 1,000: two nested loops are fast enough. Start with those.
- `n` up to 100,000: you need O(n) or O(n log n). So use a map, sorting, a window or two pointers.
- Values up to a billion, but few elements: search for the answer.
- "Sorted" in the text is never there by chance.

## Questions that narrow it down

1. Is it about **neighbours** in a row (a stretch, a substring)? Then window or prefix sums.
2. Is it about **any pairs**? Then map or two pointers.
3. Does the **order** matter? If not, may you sort?
4. Do you need to know something about **earlier** elements? Then store it.
5. Can you **check** an answer more easily than find it? Then search for it.

## The same problem, three ways

"Is there a pair with the sum `target`?"

| Way | Time | Memory | When? |
|---|---|---|---|
| try all pairs | O(n²) | O(1) | small `n`, or as a first version |
| set | O(n) | O(n) | unsorted data |
| sort, then two pointers | O(n log n) | O(1) | if the order does not matter, or it is sorted |

There is rarely one right answer. In an interview, name two ways, compare them, and choose one with a reason.

## Tools together

Harder problems combine two patterns: sort first, then use two pointers inside a loop. Or a window with a map of counts. Ask for each part separately: what is its job, and what does it cost? The slowest part decides the whole.

## When the code is wrong

Do not change things at random. Work like this:

1. Take the **smallest** input that fails.
2. Say what each variable **should** be after each step.
3. Print what it **is**, for example with `cerr << "left=" << left << "\n";`.
4. The first line where the two differ is the place of the bug.

`cerr` is a second output channel, meant for messages like these. It is not mixed with the result. Remove such lines afterwards anyway.

## A list for the edges

Go through it before every submit. It takes one minute:

- Nothing at all: an empty vector, an empty text.
- One element, and two elements.
- All elements equal.
- The answer is right at the beginning or right at the end.
- There is no answer.
- Negative numbers and zero.
- Very large numbers: does the sum still fit into an `int`?

## Talking while you think

In an interview, people cannot see your thoughts. Say what you see: "The data is sorted, so I am thinking of two pointers." A clear plan with a small bug makes a better impression than a perfect solution in silence.
