---
title: Stacks that wait
topic: Next greater element, stack design
practice: Next Greater Element I | https://leetcode.com/problems/next-greater-element-i/
practice: Min Stack | https://leetcode.com/problems/min-stack/
---
Sometimes elements wait on a stack until their answer arrives.

**Task:** for each value, find the next larger value to its right. Checking everything to the right of each value takes O(n²). Instead, let the unanswered values wait.

## Worked example

```cpp
vector<int> nextGreater(const vector<int>& nums) {
    vector<int> answer(nums.size(), -1);   // -1: none found
    stack<int> waiting;                    // indexes, not values
    for (int i = 0; i < (int)nums.size(); i++) {
        while (!waiting.empty() && nums[waiting.top()] < nums[i]) {
            answer[waiting.top()] = nums[i];   // i is the answer
            waiting.pop();
        }
        waiting.push(i);
    }
    return answer;
}
```

For `5 2 4 6`: 5 waits, and 2 waits on top of it. Then 4 answers 2. Then 6 answers 4 and 5. Finally 6 stays without an answer.

**Why is this fast?** There is a loop inside a loop, but every index is pushed once and popped at most once. That makes about 2n steps in total: O(n).

## Store indexes

An index gives you the value (`nums[i]`), the place to write the answer, and distances (`i - waiting.top()`). A value gives you only itself.

## The signal words

"Next larger", "next smaller", "how many days until" and "how far can I see" all point to a waiting stack.

## Watch it work

For `5 2 4 6`, with the values instead of the indexes:

| arrives | who gets an answer | waiting afterwards |
|---|---|---|
| 5 | nobody | 5 |
| 2 | nobody | 5 2 |
| 4 | 2 → 4 | 5 4 |
| 6 | 4 → 6, 5 → 6 | 6 |

The values that wait always **fall** from the bottom to the top. If a larger one arrived, the smaller ones below would already have been answered and removed. That is why this is called a **monotonic stack**.

This also explains why you may stop at the first one that is not smaller: everybody further down is at least as large.

## Four questions, one skeleton

| You look for | Pop while the top is |
|---|---|
| the next larger value | smaller than the new one |
| the next larger or equal value | smaller or equal |
| the next smaller value | larger than the new one |
| the next smaller or equal value | larger or equal |

Equal values are the place where most mistakes happen. Decide what should happen with `3 3` before you write the comparison.

## The answer can come from the other side

When the new element has removed everyone it beats, then whoever is still on top is **the closest one on the left that was not beaten**. So a single walk can answer two questions: who is my next larger to the right (at the pop), and who is my previous larger to the left (at the push).

```cpp
vector<int> previousGreater(const vector<int>& nums) {
    vector<int> answer;
    stack<int> open;                       // values are enough here
    for (int x : nums) {
        while (!open.empty() && open.top() <= x) open.pop();
        answer.push_back(open.empty() ? -1 : open.top());
        open.push(x);
    }
    return answer;
}
```

For `5 2 4 6` the result is `-1 5 5 -1`.

## Why O(n), once more

Do not count per round, count per **element**. Each one goes in once and leaves at most once. One single round can be long, but only if earlier rounds left many elements behind. This way of counting is called **amortized** analysis. The same argument explains why `push_back` is cheap on average.

## Designing your own stack

Some tasks ask for a stack with an extra ability. You learned how to write a class in week 3. Before you write a method, ask two questions:

1. What do I have to know at each moment, so that the answer is ready at once?
2. How do I get back to the **earlier** answer after a `pop`?

The second question is the hard one. One single variable is usually not enough, because it forgets what was true before.
