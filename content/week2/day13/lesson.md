---
title: Sorting and Big-O
topic: sort, lambdas, counting steps
practice: Height Checker | https://leetcode.com/problems/height-checker/
practice: Contains Duplicate | https://leetcode.com/problems/contains-duplicate/
---
`sort(v.begin(), v.end())` puts values in rising order. To use another order, pass a **lambda**, a small function without a name:

```cpp
sort(v.begin(), v.end(), [](int a, int b) {
    return a > b;      // true means: a goes before b
});
```

The question it answers is "must `a` come first?". Always use `<` or `>`, never `<=`: equal elements must give false.

## Worked example

Sort words by length, and equal lengths alphabetically.

```cpp
sort(words.begin(), words.end(), [](const string& a, const string& b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
});
```

## Big-O: how does the work grow?

Count the steps as `n` gets large, and keep only the biggest part.

| Code | Name | Steps for n = 100,000 |
|---|---|---|
| one loop | O(n) | 100 thousand |
| `sort` | O(n log n) | about 2 million |
| loop inside a loop | O(n²) | 10 billion |

A computer does roughly 100 million simple steps per second. So with `n = 100,000`, two nested loops are too slow, but sorting is fine.

**Sorting often removes a loop.** After a sort, equal values sit next to each other, and the closest values are neighbours. To find duplicates you compare neighbours once instead of comparing every pair.

## Lambdas in detail

```cpp
int limit = 10;
auto isBig = [limit](int x) { return x > limit; };
isBig(12);      // true
```

- `[ ]` is the **capture list**: which variables from outside may the lambda see?
- `( )` holds the parameters, and `{ }` the body.

`[limit]` takes a copy, and `[&limit]` a reference. `[=]` copies everything that is used, and `[&]` takes everything by reference. With `[ ]` it sees nothing from outside. "'limit' is not captured" is the message you get if you forget it.

A captured reference must not live longer than its variable. In `sort`, that is never a problem.

## Sorting your own structs

```cpp
struct Player { string name; int score; };

void sortByScore(vector<Player>& players) {
    sort(players.begin(), players.end(), [](const Player& a, const Player& b) {
        if (a.score != b.score) return a.score > b.score;   // best first
        return a.name < b.name;                             // then by name
    });
}
```

The shape is always the same: **if they differ in the first criterion, let it decide. Otherwise go to the next one.**

Without a second criterion, equal elements may end up in any order. `stable_sort` keeps them in the order they had before.

## Your own function for any type

`sort` works for numbers, strings and players. You can write such functions too, with a **template**:

```cpp
template <typename T>
T largestOf(const vector<T>& items) {
    T best = items[0];
    for (const T& x : items) {
        if (best < x) best = x;
    }
    return best;
}
```

`T` stands for a type that is filled in later. For `largestOf(vector<int>{3, 9})` the compiler makes a version with `int`, and for strings one with `string`. The only condition is that `<` works for the type. If it does not, you get a long error message. Look for the line that mentions your own file.

## Big-O with more care

- **One after another: add.** Two loops in a row are O(n + n), which is O(n).
- **One inside the other: multiply.** A loop over `n` with a loop over `m` inside is O(n·m).
- **Halving each time: log n.** For a million, that is only about 20 steps.
- Constants and smaller parts drop out: `3n² + 5n + 7` is O(n²).

Do not forget the hidden loops. `find`, `count`, `insert` at the front, and copying a vector are all O(n). Inside a loop they make O(n²).

Memory is measured in the same way. A second vector of the same length is O(n) extra memory, and three variables are O(1).

## Read the limits

The limits in a problem tell you what is fast enough:

| n is at most | You can afford |
|---|---|
| 20 | almost anything, even O(2ⁿ) |
| 1,000 | O(n²) |
| 100,000 | O(n log n) |
| 10,000,000 | O(n) |
