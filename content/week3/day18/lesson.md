---
title: Stack, heap, new and delete
topic: Dynamic memory, leaks, ownership
practice: Design HashSet | https://leetcode.com/problems/design-hashset/
---
So far all your variables cleaned up after themselves. Today you create things that live exactly as long as **you** decide.

## Two kinds of memory

| | Stack | Heap |
|---|---|---|
| Created by | declaring a variable | `new` |
| Lives until | the closing `}` of its block | you call `delete` |
| Size | small, a few megabytes | large |
| Speed | very fast | slower |

The stack is automatic: when a function ends, all its local variables are gone. The heap is a large storage hall. You ask for a place, you get its address, and you must give the place back.

## new and delete

```cpp
int* p = new int(42);     // make an int on the heap
cout << *p;               // 42
delete p;                 // give it back
p = nullptr;              // so that nobody uses it by mistake
```

`p` itself is an ordinary local variable on the stack. Only the thing it points to is on the heap. `delete p` destroys **the target**, not the pointer.

For a row of values there is a second form, with brackets:

```cpp
int n = 5;
int* a = new int[n]();    // n ints; the () sets them all to 0
a[2] = 7;
delete[] a;               // brackets again
```

This is the point of it: `n` may be decided while the program runs. A plain array `int a[5]` needs a size that is known when you compile. `vector` does exactly this for you, on the inside.

**Match the pairs:** `new` with `delete`, and `new[]` with `delete[]`.

## Worked example

A function returns an array that outlives it.

```cpp
int* firstSquares(int n) {
    int* result = new int[n];
    for (int i = 0; i < n; i++) result[i] = i * i;
    return result;            // the address survives, and so does the array
}
```

```cpp
int* squares = firstSquares(4);     // 0 1 4 9
cout << squares[3];
delete[] squares;                   // the caller must do this
```

With a local `int result[100];` this would be a bug. That array dies at the closing brace, and the caller would get a dangling pointer.

## Who has to delete?

The one who must call `delete` is the **owner**. In the example, ownership passes from the function to the caller. For every `new`, you should be able to say who the owner is. If you cannot, you have found your next bug.

## The four classic mistakes

**1. The leak.** You lose the last pointer without deleting. The memory stays taken until the program ends.

```cpp
int* p = new int(1);
p = new int(2);       // nobody knows where the 1 is any more
delete p;
```

An early `return` between `new` and `delete` leaks too. That is the most common version in real code.

**2. Use after free.** You follow a pointer after `delete`. It may even seem to work, because the old value is often still there.

**3. Double delete.** Two pointers have the same target, and both get deleted.

**4. The wrong pair.** `new int[5]` with `delete` instead of `delete[]`.

`delete` on a null pointer is allowed and does nothing.

This app compiles your code with a **sanitizer**, a guard that reports all four, including leaks. Outside, you turn it on yourself: `g++ -g -fsanitize=address,undefined main.cpp`. Without it, these mistakes can stay silent for months.

## Objects on the heap

```cpp
struct Player { string name; int score; };
Player* p = new Player{"Mia", 10};
p->score++;
delete p;
```

A heap object can point to another one, and that one to the next. That is how lists and trees are built. When you delete such a chain, **read the next address before you delete the current object**, because afterwards you must not look at it any more.

## Should you write new at all?

In modern C++, rarely. `vector`, `string` and the smart pointers from tomorrow do it for you. But you have to know what happens underneath: interviews ask about it, older code is full of it, and lists and trees make no sense without it.
