---
title: Loops that stop on time
topic: for, while, running totals
practice: Count the Digits That Divide a Number | https://leetcode.com/problems/count-the-digits-that-divide-a-number/
practice: Fizz Buzz | https://leetcode.com/problems/fizz-buzz/
---
A loop repeats work. Pick the kind by asking one question: do I know how many times?

- **Yes:** use `for`. `for (int i = 0; i < n; i++)` runs exactly `n` times, with `i` going from `0` to `n - 1`.
- **No:** use `while`. It runs as long as its condition is true.

Most loops carry an **accumulator**: a variable made before the loop and updated inside it. Choose its starting value with care. A sum starts at `0`, a product starts at `1`, and a count starts at `0`.

## Worked example

Add up the digits of a number.

```cpp
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int sum = 0;           // accumulator
    while (n > 0) {        // digits remain
        sum += n % 10;     // use the last digit
        n /= 10;           // drop the last digit
    }
    cout << sum << "\n";
    return 0;
}
```

For `472`, `n` goes 472, 47, 4, 0 and `sum` goes 0, 2, 9, 13.

## Before you run it, check three things

1. **Start:** what are the values before the first round?
2. **Stop:** what makes the condition false?
3. **Step:** does every round move towards that stop?

If the step is missing, the loop never ends. If the stop is off by one, you do one round too many or too few.

## Conditions

```cpp
int age = 20;
if (age < 13) {
    cout << "child\n";
} else if (age < 20) {
    cout << "teen\n";
} else {
    cout << "adult\n";
}
```

Only the **first** true branch runs. Combine conditions with `&&` (and), `||` (or) and `!` (not). C++ stops as soon as the answer is clear, so in `b != 0 && a / b > 2` the division never happens with a zero.

Two classic mistakes: `if (x = 5)` assigns and is always true, and `1 < x < 10` does not do what maths does. Write `1 < x && x < 10`.

For a short choice between two values there is `int big = a > b ? a : b;`.

## switch

To compare one whole number or character with fixed values, `switch` is easier to read:

```cpp
char command = 'r';
switch (command) {
    case 'l': cout << "left\n"; break;
    case 'r': cout << "right\n"; break;
    default:  cout << "unknown\n";
}
```

Without `break`, it runs on into the next case. That is hardly ever what you want.

If the values have names, define an `enum class` instead of using bare numbers:

```cpp
enum class Direction { Left, Right, Up, Down };
Direction d = Direction::Left;
if (d == Direction::Left) cout << "turning left\n";
```

## Leaving a loop early

- `break` ends the loop at once.
- `continue` skips the rest of this round and goes on with the next one.

```cpp
for (int i = 1; i <= 10; i++) {
    if (i % 2 == 0) continue;   // skip even numbers
    if (i > 7) break;           // stop completely
    cout << i << " ";           // 1 3 5 7
}
```

There is a third kind of loop, `do { ... } while (condition);`. It tests at the end, so the body runs **at least once**. Mind the semicolon.

## Loops in loops

The inner loop runs completely for every single round of the outer one:

```cpp
for (int row = 1; row <= 3; row++) {
    for (int star = 0; star < row; star++) cout << "*";
    cout << "\n";
}
```

It prints one, two and three stars. In total the inner body runs 1 + 2 + 3 = 6 times.

## Reading until the input ends

`cin >> x` can be used as a condition. It is false when nothing is left to read:

```cpp
int x, sum = 0;
while (cin >> x) sum += x;
```

## i++ and ++i

Both add 1. `i++` gives back the **old** value and `++i` the **new** one. On a line of its own, there is no difference.

## Find the bug with a table

Write one column per variable and one line per round, and fill it in by hand. Ten lines on paper find more bugs than an hour of guessing.
