---
title: Strings and characters
topic: Indexing, char arithmetic, building text
practice: To Lower Case | https://leetcode.com/problems/to-lower-case/
practice: Jewels and Stones | https://leetcode.com/problems/jewels-and-stones/
---
In C a string was a `char` array that ended in `'\0'`. In C++, use `string` from `<string>`. It knows its own length, it grows, and `==` compares the text.

```cpp
string s = "cat";
s[0];          // 'c'
s.size();      // 3
s += 's';      // "cats"
```

**A `char` is a small number.** The letters `'a'` to `'z'` sit next to each other, and so do the digits. That gives you some handy tricks:

- `c - '0'` turns the digit `'7'` into the number `7`.
- `c - 'a'` turns a letter into a position from 0 to 25.
- `c >= 'a' && c <= 'z'` asks whether `c` is a small letter.

Single quotes make a `char`, and double quotes make a string.

## Worked example

Turn every small letter into a capital.

```cpp
#include <string>
using namespace std;

string shout(const string& s) {
    string result;                       // starts empty
    for (char c : s) {                   // each character in turn
        if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
        result += c;                     // build the answer
    }
    return result;
}
```

`for (char c : s)` reads as "for each character `c` in `s`". Use it when you do not need the index.

`c` is a copy here, so changing it does not change `s`. Write `char& c` if you want to change the string itself.

## Useful parts of string

```cpp
string s = "robot";
s.empty();            // false
s.back();             // 't'
s[0] = 'R';           // characters can be changed: "Robot"
s += "ics";           // "Robotics"
s.pop_back();         // "Robotic"
string line(5, '-');  // "-----"
s == "Robotic";       // true
```

An index past the end is a bug, just as with arrays. For an empty string, neither `s[0]` nor `s.back()` gives you a character you can use, so check `empty()` first.

## Characters and their numbers

Each character is stored as a number, according to the ASCII table. You need only the idea, not the numbers:

| Characters | Numbers |
|---|---|
| `'0'` to `'9'` | 48 to 57 |
| `'A'` to `'Z'` | 65 to 90 |
| `'a'` to `'z'` | 97 to 122 |

As soon as you calculate with a `char`, the result is an `int`. That leads to a surprise:

```cpp
char c = 'a';
cout << c + 1 << "\n";          // 98: a number
cout << char(c + 1) << "\n";    // b
c++;                            // c is 'b' now
```

And `'7'` is not `7`. The character has the number 55. That is why you subtract `'0'`.

## Ready-made questions

`<cctype>` has functions that save you the comparisons:

```cpp
char c = 'g';
if (isalpha(c)) cout << "letter\n";
if (isdigit(c)) cout << "digit\n";
if (isupper(c)) cout << "capital\n";
char big = toupper(c);           // 'G'
```

There are also `islower`, `isspace`, `isalnum` and `tolower`. Learn to write the comparisons yourself first, so that you know what these do.

## A number from its digits

```cpp
int toNumber(const string& digits) {
    int value = 0;
    for (char c : digits) value = value * 10 + (c - '0');
    return value;
}
```

For `"472"`, `value` goes 0, 4, 47, 472. Times ten makes room, and the new digit moves in. The same idea works for binary numbers, with 2 instead of 10.

## With or without an index?

Use `for (char c : s)` if the character is all you need. Use an index if you need the position, a neighbour, or two places at once.

## Signs with a backslash

`'\n'` is a new line, `'\t'` a tab, `'\''` a single quote and `'\\'` one backslash. Each of them is **one** character.

## "a" is not 'a'

`"a"` is a text with one letter, and `'a'` is a character. `s == 'a'` does not compile. Compare `s == "a"` or `s[0] == 'a'`.
