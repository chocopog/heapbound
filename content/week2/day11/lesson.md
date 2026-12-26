---
title: pair and struct
topic: Keeping values together
practice: Find the Highest Altitude | https://leetcode.com/problems/find-the-highest-altitude/
practice: Maximum Population Year | https://leetcode.com/problems/maximum-population-year/
---
Some values belong together: a name and a score, or a value and its position. A `pair` holds two of them.

```cpp
#include <utility>
pair<string, int> p = {"Mia", 91};
p.first;                       // "Mia"
p.second;                      // 91
auto [name, score] = p;        // unpack into two variables
```

`auto` lets the compiler work out the type. The last line is called a structured binding. It saves you from remembering what `first` meant.

## Worked example

Return the largest value **and** where it is.

```cpp
pair<int, int> largest(const vector<int>& nums) {
    pair<int, int> best = {nums[0], 0};      // value, index
    for (int i = 1; i < (int)nums.size(); i++) {
        if (nums[i] > best.first) best = {nums[i], i};
    }
    return best;
}
```

Value and index always change in the same step, so they cannot drift apart.

## Comparing pairs

`<` compares `first`, and looks at `second` only when the firsts are equal. So `{1, 9} < {2, 0}` is true, and `{2, 0} < {2, 5}` is true. You will use this for sorting in two days.

## More than two values

Use a `struct` and give each value a name:

```cpp
struct Player {
    string name;
    int score;
    int level;
};
Player p = {"Mia", 91, 4};
p.level;
```

In C++ you write `Player`, not `struct Player`.

## Structs in vectors

This is what you will use most: one row for each thing.

```cpp
struct Player {
    string name;
    int score = 0;
};

string bestPlayer(const vector<Player>& players) {
    string best = "nobody";
    int top = -1;
    for (const Player& p : players) {
        if (p.score > top) {
            top = p.score;
            best = p.name;
        }
    }
    return best;
}
```

```cpp
vector<Player> team = {{"Mia", 91}, {"Bo", 78}};
team.push_back({"Lin", 85});
team[1].score += 20;
cout << bestPlayer(team);        // Bo
```

The other way is one vector for the names and another for the scores. Then both must always be sorted and changed together, and sooner or later somebody forgets it. **What belongs together goes into one struct.**

`int score = 0;` inside the struct is a default value. It is used if you do not give one.

## Functions in a struct

A struct can hold functions as well. They see its members directly:

```cpp
struct Point {
    int x = 0;
    int y = 0;
    int distance() const { return abs(x) + abs(y); }   // to 0,0
};
```

`Point{3, -4}.distance()` is 7. You will find out all about this in week 3, when structs grow into classes.

## Comparing structs

Pairs can be compared at once, but your own structs cannot. C++ does not know what "equal" means for them. For simple cases you can ask it to compare member by member:

```cpp
struct Cell {
    int row, col;
    bool operator==(const Cell&) const = default;
};
```

Now `Cell{1, 2} == Cell{1, 2}` is true.

## Three values without a struct

`tuple<int, int, string>` holds any number of values, and `auto [a, b, c] = t;` unpacks it. A pair inside a pair works too: `pair<int, pair<int, int>>`. But `p.second.first` tells the reader nothing. As a rule:

- Two values with an obvious meaning, for a short time: `pair`.
- Three or more, or values that travel through your program: `struct` with good names.

## Copies and references when unpacking

```cpp
vector<pair<string, int>> scores = {{"Mia", 91}, {"Bo", 78}};
for (auto [name, score] : scores) score++;          // changes copies: no effect
for (auto& [name, score] : scores) score++;         // changes the vector
for (const auto& [name, score] : scores) {          // only reads
    cout << name << " " << score << "\n";
}
```

These are the same three choices as on day 4: copy, `&`, or `const &`.
