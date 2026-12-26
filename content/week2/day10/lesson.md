---
title: string toolbox
topic: substr, find, to_string, stringstream
practice: Defanging an IP Address | https://leetcode.com/problems/defanging-an-ip-address/
practice: Length of Last Word | https://leetcode.com/problems/length-of-last-word/
---
You can already index and build strings. These methods save you from writing loops by hand.

| Call | Result for `s = "notebook"` |
|---|---|
| `s.substr(4, 3)` | `"boo"`: start at 4, take 3 |
| `s.substr(4)` | `"book"`: from 4 to the end |
| `s.find("book")` | `4`, the first position |
| `s.find('z')` | `string::npos`, meaning "not found" |
| `to_string(42)` | `"42"` |
| `stoi("42")` | `42` |

The second number of `substr` is a **length**, not an end position. That is the classic mistake.

Always compare a `find` result with `string::npos`. Position `0` is a real match, and `if (s.find("n"))` treats it as false.

## Worked example

Split a sentence into words with `stringstream`. It behaves like `cin`, but reads from a string.

```cpp
#include <sstream>
#include <string>
#include <vector>
using namespace std;

vector<string> words(const string& text) {
    stringstream in(text);
    vector<string> result;
    string word;
    while (in >> word) {      // false when nothing is left
        result.push_back(word);
    }
    return result;
}
```

`>>` skips any number of spaces, so double spaces do no harm.

Strings compare in dictionary order: `"apple" < "banana"` is true. Capitals come before small letters.

## Changing strings

```cpp
string s = "notebook";
s.replace(0, 4, "note-");      // from 0, 4 characters: "note-book"
s.erase(4, 1);                 // from 4, 1 character: "notebook"
s.insert(4, "s and ");         // "notes and book"
```

All three move the rest of the text, so they take O(n). In a loop, it is usually better to build a new string with `+=`.

## Every match, not only the first

`find` takes a second argument: where to start looking.

```cpp
int countMatches(const string& text, const string& word) {
    int count = 0;
    size_t at = text.find(word);
    while (at != string::npos) {
        count++;
        at = text.find(word, at + 1);     // go on after this match
    }
    return count;
}
```

Store the position as `size_t` or `auto`, not as `int`. `npos` is the largest `size_t` there is. `rfind` searches from the back.

## Splitting at any character

`getline` accepts a third argument: the character to stop at.

```cpp
vector<string> split(const string& text, char mark) {
    stringstream in(text);
    vector<string> parts;
    string part;
    while (getline(in, part, mark)) parts.push_back(part);
    return parts;
}
```

`split("a,b,,c", ',')` gives `a`, `b`, an empty part and `c`. That is the difference from `>>`, which never gives you empty parts.

## Building text

`ostringstream` works like `cout`, but it collects everything in a string:

```cpp
ostringstream out;
out << "Total: " << 42 << " points";
string message = out.str();
```

## Files work the same way

```cpp
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

int main() {
    ofstream out("scores.txt");
    out << "Mia 91\n";
    out.close();

    ifstream in("scores.txt");
    if (!in) {
        cout << "Cannot open the file\n";
        return 1;
    }
    string name;
    int score;
    while (in >> name >> score) cout << name << ": " << score << "\n";
    return 0;
}
```

`cin`, a string and a file: all three are **streams**, and you read them all with `>>` and `getline`. Always check that opening the file worked. You can try this program on your own computer. In this app your code runs in a closed box, where files are not kept.

## When stoi goes wrong

`stoi("12abc")` returns 12 and ignores the rest. `stoi("abc")` throws `invalid_argument`, and a number that is too large throws `out_of_range`. You will learn how to catch these on day 19.

## Two traps

- `"a" + "b"` does not compile. These are plain C texts, not strings. At least one side must be a real `string`: `string("a") + "b"`.
- `s.substr(start)` with `start > s.size()` throws `out_of_range`. `start == s.size()` is fine and gives an empty string.
