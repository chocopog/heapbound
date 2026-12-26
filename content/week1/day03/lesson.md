---
title: Functions, one job each
topic: Parameters, return values, early return
practice: Palindrome Number | https://leetcode.com/problems/palindrome-number/
practice: Power of Two | https://leetcode.com/problems/power-of-two/
---
A function takes values in, does one job and hands one value back.

`bool isEven(int n)` says it all: the name, what goes in (`int n`) and what comes out (`bool`). This first line is the **signature**. LeetCode gives you the signature and you write the body.

`return` ends the function at once. That makes yes/no questions easy: **return false the moment you find a problem, and return true at the end if you found none.**

## Worked example

Is `n` a prime number?

```cpp
bool isPrime(int n) {
    if (n < 2) return false;            // special cases first
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) return false;   // found a divisor: done
    }
    return true;                        // nothing found
}
```

`d * d <= n` is enough, because every divisor above the square root has a partner below it.

A common mistake is to write `else return true;` inside the loop. That answers after looking at only one divisor.

## From now on

Exercises ask for a function, not a whole program. **Do not write `main`.** The tests have their own `main`, which reads each argument from one line of input, calls your function and prints what it returns.

A `bool` is printed as `true` or `false`. If you want to look at something while you work, press Run.

## What happens during a call

1. The arguments are computed.
2. They are **copied** into the parameters.
3. The body runs until `return`.
4. The call is replaced by the returned value.

So in `int y = square(3) + 1;`, `square(3)` turns into `9`. The names of the parameters mean nothing outside, and the caller may use quite different ones.

A function that only does something and gives nothing back has the type `void`. You can leave it early with a plain `return;`.

## Scope: where a name lives

A variable exists from its declaration to the closing `}` of its block.

```cpp
int total = 0;
for (int i = 0; i < 3; i++) {
    int twice = i * 2;       // new in every round
    total += twice;
}
// neither i nor twice exists here
```

Declare a variable as late and as deep inside as you can. If you declare the same name again in an inner block, it **hides** the outer one. That is allowed, and it is nearly always a mistake.

Avoid global variables. Any function can change them, so no function can be understood on its own. Global **constants** are fine.

## Declaration and definition

The compiler reads from top to bottom, so it must know a function before you call it. You can announce it first and write it later:

```cpp
int twice(int x);                      // declaration: ends with ;

int fourTimes(int x) { return twice(twice(x)); }

int twice(int x) { return 2 * x; }     // definition: has a body
```

In large projects the declarations go into **header files** (`.h`), and the definitions into `.cpp` files. "Undefined reference" means that something was declared but the definition was never found.

## Overloading and default values

Functions may share a name if their parameters differ. The compiler picks the one that fits:

```cpp
int area(int side) { return side * side; }
int area(int width, int height) { return width * height; }
```

A different return type alone is not enough. Parameters can also have a default value, from right to left:

```cpp
void line(int length, char symbol = '-') {
    for (int i = 0; i < length; i++) cout << symbol;
    cout << "\n";
}
```

`line(5)` prints dashes, and `line(5, '*')` prints stars.

## How to cut a problem into functions

- If you can describe it only with "and", make two functions.
- Name it after its result (`largestDigit`) or its action (`printTable`). Yes/no functions read well with `is` or `has`.
- **Compute or print, but not both.** A function that returns its result can be tested and used again.

Every path must end in a `return`. "Control reaches end of non-void function" means that there is a way through your function without one, and the caller then gets garbage.
