---
title: stack
topic: Last in, first out
practice: Valid Parentheses | https://leetcode.com/problems/valid-parentheses/
practice: Baseball Game | https://leetcode.com/problems/baseball-game/
---
A stack works like a pile of plates: you add and remove only at the top. The last one in is the first one out.

```cpp
#include <stack>
stack<int> s;
s.push(4);
s.push(9);
s.top();       // 9: look, without removing
s.pop();       // removes 9 and returns nothing
s.empty();     // false: 4 is still there
```

**Never call `top()` or `pop()` on an empty stack.** Check `empty()` first. Most stack bugs are a missing check.

## Worked example

Remove neighbouring equal letters again and again. `abbac` loses `bb`, then `aa`, and `c` remains.

```cpp
string cancel(const string& text) {
    stack<char> s;
    for (char c : text) {
        if (!s.empty() && s.top() == c) s.pop();  // cancels out
        else s.push(c);
    }
    string result;
    while (!s.empty()) {
        result += s.top();
        s.pop();
    }
    reverse(result.begin(), result.end());        // came out backwards
    return result;
}
```

## When to think of a stack

- Something must match the **most recent** open thing: brackets, tags, undo.
- A new item can cancel or finish the previous one.
- You would like to look back at the last item that is still unfinished.

At the end, always ask: **what does it mean if the stack is not empty?** With brackets, it means something was never closed.

## Following the example

For `abbac`:

| letter | what happens | stack afterwards |
|---|---|---|
| a | push | a |
| b | push | a b |
| b | equal to the top: pop | a |
| a | equal to the top: pop | empty |
| c | push | c |

Notice how the second `a` meets the first one, although two letters stood between them. They had already cancelled each other out. The stack always shows **what is still open**.

## Why does pop return nothing?

First look with `top()`, then remove with `pop()`. These two lines belong together so often that you should learn them as a pair:

```cpp
stack<int> s;
s.push(9);
int x = s.top();
s.pop();
```

`int x = s.pop();` does not compile.

You cannot loop over a stack either. To see everything, you have to take it apart. If you need to look inside, use a `vector` as a stack: `push_back`, `back` and `pop_back` do the same job. And a `string` works well as a stack of characters, because in the end it already is the result.

## The stack you use all the time

Function calls work in exactly this way. If `main` calls `f` and `f` calls `g`, then `g` finishes first, then `f`, then `main`. The computer puts the local variables and the place to return to on the **call stack**. You already met this memory on day 18.

## Classes with <...>

`stack` is a **class template**. You could write a simple one yourself, with what you know from week 3:

```cpp
template <typename T>
class SimpleStack {
public:
    void push(const T& x) { items.push_back(x); }
    void pop() { items.pop_back(); }
    const T& top() const { return items.back(); }
    bool empty() const { return items.empty(); }

private:
    vector<T> items;
};
```

`SimpleStack<int>` and `SimpleStack<string>` are two different classes that the compiler builds from this one plan. The real `stack` is made in the same way: a thin shell around another container, which allows only a few actions. That is encapsulation from day 15. Because you **cannot** touch the middle, you cannot break the rule either.

## Three checks for every stack problem

1. **Too early:** a closing element arrives, and the stack is empty.
2. **Wrong partner:** the top does not match.
3. **Too late:** the input is finished, but the stack is not empty.

If you test one input for each of these, you will find most bugs before you submit.
