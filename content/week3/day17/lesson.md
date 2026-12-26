---
title: Pointers
topic: Addresses, *, &, nullptr, ->
practice: Reverse String | https://leetcode.com/problems/reverse-string/
---
Every variable lives somewhere in memory, and that place has a number: its **address**. A **pointer** is a variable that stores an address.

```cpp
int x = 5;
int* p = &x;       // p holds the address of x
cout << *p;        // 5: go to the address and look
*p = 8;            // go there and write
cout << x;         // 8: x itself has changed
```

Two symbols do all the work:

- `&x` means "the **address of** x".
- `*p` means "the thing p **points to**". This is called dereferencing.

It is confusing that both symbols have a second job in declarations. `int* p` says "p is a pointer to int", and `int& r` says "r is a reference". **In a declaration they are part of the type. In an expression they are actions.**

## The pointer and its target

A pointer gives you two things that can change. Keep them apart:

```cpp
int a = 1, b = 2;
int* p = &a;
*p = 10;       // changes the target: a is 10
p = &b;        // changes the pointer: now it points to b
*p = 20;       // b is 20, a is still 10
```

Draw it: a box for every variable, and an arrow from each pointer. `*p = ...` writes into the box at the end of the arrow. `p = ...` moves the arrow. Nearly every pointer mistake comes from mixing up these two.

After `int* q = p;` there are two arrows to **the same** box. Copying a pointer never copies the target.

## Pointing at nothing

`nullptr` means "points to nothing". It is perfectly fine to store it, compare it and pass it around. Only `*p` with a null pointer crashes, so check first:

```cpp
int* p = nullptr;
if (p != nullptr) cout << *p;
```

A pointer that was never given a value is worse. It points to a random place. Always start with an address or with `nullptr`.

## Worked example

A function can use a pointer to say "here it is" or "there is none".

```cpp
int* firstNegative(vector<int>& nums) {
    for (int& x : nums) {          // & : the real element, no copy
        if (x < 0) return &x;
    }
    return nullptr;
}
```

The caller can then change the element directly:

```cpp
vector<int> v = {4, -2, 7};
int* found = firstNegative(v);
if (found != nullptr) *found = 0;     // v is now 4 0 7
```

Without the `&` in the loop, `x` would be a copy that disappears, and you would return an address where nothing lives any more. That is a **dangling pointer**.

## Pointers to objects

`(*p).name` follows the pointer and then takes a member. Because this is so common, there is a shorter way: `p->name`.

```cpp
struct Player { string name; int score; };
Player mia = {"Mia", 10};
Player* p = &mia;
p->score += 5;       // the same as (*p).score += 5
```

Dot for an object, arrow for a pointer to an object.

## Pointers and arrays

The name of an array turns into a pointer to its first element. If you add 1 to a pointer, it moves on by one **element**, not by one byte.

```cpp
int a[4] = {3, 1, 4, 1};
int* p = a;          // points to a[0]
cout << *(p + 2);    // 4, the same as a[2]
p++;                 // now points to a[1]
```

So a range can be given by two pointers: the first element, and **one past the last**. You know that idea from iterators, which were built to feel like pointers:

```cpp
int sum(const int* begin, const int* end) {
    int total = 0;
    for (const int* p = begin; p != end; p++) total += *p;
    return total;
}
```

`const int*` means that you may look at the target but not change it.

## Reference or pointer?

| | Reference | Pointer |
|---|---|---|
| Can be "nothing" | no | yes, `nullptr` |
| Can move to another target | no | yes |
| How you use it | like the variable itself | `*p`, `p->` |

Use a reference when there is always a target. Use a pointer when there may be none, or when it has to move.
