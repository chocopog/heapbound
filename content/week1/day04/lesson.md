---
title: References
topic: &, const &, and when to copy
---
A normal parameter is a **copy**. A reference parameter, written with `&`, is **another name for the caller's variable**. Changing it changes the original.

| You write | The function gets | Use it when |
|---|---|---|
| `int x` | a copy | the value is small |
| `int& x` | the original | you must change it |
| `const string& s` | the original, read-only | it is big and you only read it |

In C you did this with pointers: `void f(int* x)` with `*x = 5`. A reference does the same job without the `*`, and it can never be null.

## Worked example

Put two values in order, smallest first.

```cpp
void order(int& a, int& b) {
    if (a > b) {
        int saved = a;   // keep a before we overwrite it
        a = b;
        b = saved;
    }
}
```

After `int x = 9, y = 4; order(x, y);` the values are `x = 4` and `y = 9`. Without the `&`, nothing would change outside the function.

The `saved` variable matters. If you write `a = b; b = a;`, the old `a` is already gone. The standard library has this step ready as `swap(a, b)`.

## Rules to remember

- A reference must be tied to a variable when it is created, and it stays tied to it.
- Never return a reference to a local variable. The variable is gone when the function ends.

## See it in memory

```cpp
int x = 5;
int copy = x;      // a second box with its own 5
int& alias = x;    // a second name on the first box
alias = 9;         // x is 9, copy is still 5
```

`alias = y` later does **not** tie the reference to `y`. It copies the value of `y` into `x`.

## What you may pass

A plain `int&` needs a real variable, because it may be changed:

```cpp
void addOne(int& n) { n++; }
void show(const string& text) { cout << text << "\n"; }

int demo() {
    int a = 1;
    addOne(a);          // fine
    // addOne(5);       // error: 5 is not a variable
    show("hello");      // fine: const& also accepts temporary values
    return a;
}
```

This is why "cannot bind non-const lvalue reference" appears: you handed a temporary value to a `&` without `const`.

## const is a promise

With `const`, you tell both the reader and the compiler that you will not change something. If you do it by accident, the code does not compile. A bug you see while compiling is the cheapest kind.

Work from this order whenever you write a parameter:

1. Do I have to change the caller's variable? Then `T&`.
2. Is it big, like a `string` or a `vector`? Then `const T&`.
3. Otherwise a plain `T`: numbers, `char` and `bool` are cheap to copy.

How much does it matter? Copying a vector with a million numbers costs a million steps, on **every call**. A reference costs one.

## Return value or reference parameter?

If there is one result, **return it**. `int best = largest(v);` is easier to read than `largest(v, best);`, where nobody can see that `best` changes. Do not worry about returning a large `string` or `vector`. C++ hands it over without copying it element by element.

Use reference parameters if the function should change something that already exists, as in `order(a, b)`.

## References in loops

The same three choices exist in a range-for, which you will meet in two days:

```cpp
int data[3] = {1, 2, 3};
for (int x : data) x *= 2;        // changes copies: no effect
for (int& x : data) x *= 2;       // changes the array: 2 4 6
```

## The dangling reference

```cpp
const string& broken() {
    string text = "gone";
    return text;          // BUG: text dies here
}
```

The compiler warns: "reference to local variable returned". Take that warning seriously. Return a `string` by value instead.
