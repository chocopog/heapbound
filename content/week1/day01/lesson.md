---
title: Values, input and output
topic: Types, cin and cout, integer division
practice: Add Two Integers | https://leetcode.com/problems/add-two-integers/
practice: Convert the Temperature | https://leetcode.com/problems/convert-the-temperature/
---
A program reads values, changes them and prints a result. Today you wake up the syntax for that.

- `int` holds whole numbers up to about 2 billion. `long long` holds far bigger ones.
- `double` holds decimals.
- `char` holds one character, and `bool` holds `true` or `false`.

**Integer division drops the remainder.** `7 / 2` is `3`. The `%` operator gives what is left over, so `7 % 2` is `1`. If either side is a `double`, you get `3.5`.

## Worked example

Read a number of minutes. Print it as hours and minutes.

```cpp
#include <iostream>
using namespace std;

int main() {
    int total;
    cin >> total;              // read one number
    int hours = total / 60;    // whole hours
    int minutes = total % 60;  // what is left
    cout << hours << "h " << minutes << "m\n";
    return 0;
}
```

For the input `135` it prints `2h 15m`.

## When the page is blank

Write these four lines as comments first, then fill in code under each one:

1. What do I read?
2. What do I compute?
3. What do I print?
4. Which input could break it?

Almost every exercise in this course fits that plan. Use it every time, even when it feels too easy.

## What happens to your code

C++ is **compiled**. The compiler `g++` translates your whole text into a program before anything runs. That gives you two kinds of errors:

- **Compile errors:** the text breaks a rule of the language. Nothing runs at all. Read the **first** message first, because later ones are often only echoes of it.
- **Runtime errors and wrong results:** the program runs but does the wrong thing.

`#include <iostream>` brings in input and output. `using namespace std;` lets you write `cout` instead of `std::cout`. The program starts at `main`, and `return 0;` means "all went well".

## Variables in detail

```cpp
int apples = 3;            // type, name, first value
const int LIMIT = 100;     // can never change
double price = 2.5;
char grade = 'A';
bool open = true;
auto count = 7;            // the compiler picks int
```

A local `int x;` without a value contains **garbage**, not 0. Always give a first value, unless `cin` fills it in the next line. Use `const` for everything that should stay the same: then the compiler guards it for you.

| Type | Usual size | Range |
|---|---|---|
| `char` | 1 byte | 256 different values |
| `int` | 4 bytes | about ±2.1 billion |
| `long long` | 8 bytes | about ±9 · 10^18 |
| `double` | 8 bytes | about 15 correct digits |

If a result does not fit into an `int`, that is **overflow**, and the program may do anything. `int a = 100000; a * a` already overflows. Convert **before** you multiply: `(long long)a * a`.

## Converting on purpose

```cpp
int sum = 7;
double wrong = sum / 2;                       // 3: divided as int first
double right = static_cast<double>(sum) / 2;  // 3.5
int cut = static_cast<int>(3.99);             // 3: cuts off, does not round
```

`static_cast<double>(x)` is the clear C++ form, and `(double)x` is the short old one. The type of the **left side** of `=` does not help: the division is finished before the result is stored.

A `double` is not exact. `0.1 + 0.2 == 0.3` is false. Do not compare doubles with `==`, and store money as whole cents.

## Reading a whole line

`cin >> x` skips spaces and stops at the next one. For a text with spaces, use `getline`:

```cpp
int age;
string name;
cin >> age;
cin.ignore();              // drop the line end that >> left behind
getline(cin, name);        // the whole next line
```

Forgetting `cin.ignore()` between the two is a famous trap: `getline` then reads an empty line.
