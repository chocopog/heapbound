---
title: Recursion
topic: A function that calls itself
practice: Fibonacci Number | https://leetcode.com/problems/fibonacci-number/
practice: Climbing Stairs | https://leetcode.com/problems/climbing-stairs/
practice: Power of Three | https://leetcode.com/problems/power-of-three/
---
A recursive function solves a problem by asking itself for the answer to a **smaller** one. It needs two parts:

1. **Base case:** the smallest input, answered directly.
2. **Step:** make the problem smaller, call yourself, and use the result.

## Worked example

Add up the digits of `n`.

```cpp
int digitSum(int n) {
    if (n < 10) return n;                 // base case
    return n % 10 + digitSum(n / 10);     // last digit + the rest
}
```

`digitSum(472)` waits for `digitSum(47)`, which waits for `digitSum(4)`. That one returns 4. Then 7 + 4 = 11 comes back, and finally 2 + 11 = 13.

Each waiting call is kept on the **call stack**, which is a stack like the one from day 26. Without a base case it overflows.

## Trust the call

Do not follow every level in your head. Ask instead: **if the call on the smaller input is right, is my line right?** If so, and the base case is right too, everything is right.

## Code before and after the call

A line before the recursive call runs on the way down. A line after it runs on the way back, in reverse order.

## Remember results

Some recursions ask the same question again and again. Store each answer in a map or vector and look there first. That is called **memoization**, and it can turn billions of calls into a few dozen.

## Watch the call stack

`digitSum(472)`, step by step. Each call has its **own** `n`:

```
digitSum(472)
│  waits: 2 + digitSum(47)
│  │  waits: 7 + digitSum(4)
│  │  │  base case: returns 4
│  │  returns 7 + 4 = 11
│  returns 2 + 11 = 13
```

Down, then up. Nothing is added on the way down. The additions happen only on the way back.

## Before and after

```cpp
void countdown(int n) {
    if (n == 0) return;
    cout << "down " << n << "\n";     // on the way down
    countdown(n - 1);
    cout << "up " << n << "\n";       // on the way back
}
```

`countdown(2)` prints `down 2`, `down 1`, `up 1`, `up 2`. When a call comes back, its local variables still have the values from before. That is because each call has its own place on the stack.

## Three ways to get it wrong

1. **The base case is missing**, or it is skipped. `if (n == 0)` is never true if you start with an odd number and subtract 2 each time.
2. **The problem does not get smaller:** `f(n)` calls `f(n)`.
3. **The result is thrown away:** `digitSum(n / 10);` on its own line, without `return` or `+`.

The first two end in a **stack overflow**. The stack usually has room for a few megabytes, which is enough for tens of thousands of simple calls, but not for millions.

## Memoization

Fibonacci is the classic example. Each number is the sum of the two before it. Written simply, `fib(40)` makes hundreds of millions of calls, because it computes the same values again and again. With a memory, each value is computed only once:

```cpp
long long fib(int n, unordered_map<int, long long>& known) {
    if (n <= 1) return n;
    auto it = known.find(n);
    if (it != known.end()) return it->second;            // already known
    long long result = fib(n - 1, known) + fib(n - 2, known);
    known[n] = result;                                   // remember it
    return result;
}
```

From O(2ⁿ) down to O(n), with three more lines. Note the `&`: without it, every call would write to its own copy.

## Extra parameters

Often the recursion needs more parameters than the task gives you, such as a position or a memory. Then write two functions: the one that was asked for, and a **helper** that does the work.

```cpp
int sumFrom(const vector<int>& nums, size_t i) {
    if (i == nums.size()) return 0;
    return nums[i] + sumFrom(nums, i + 1);
}

int sum(const vector<int>& nums) { return sumFrom(nums, 0); }
```

Pass the vector as `const &` and move an index. Copying a shorter vector in every call would make it O(n²).

## Try, go on, take back

If a recursion has to try several possibilities, there is a fixed pattern: **choose** one, **call** yourself for the rest, then **undo** the choice. This is called backtracking. The undo is needed because all calls share the same object.

## Recursion or a loop?

Anything recursive can also be done with a loop, if necessary with your own stack. Use a loop if you simply go through a row. Use recursion if a problem consists of **smaller problems of the same kind**: nested brackets, folders inside folders, and above all trees.
