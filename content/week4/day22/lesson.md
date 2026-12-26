---
title: unordered_map: counting
topic: Key and value, counting things
practice: Valid Anagram | https://leetcode.com/problems/valid-anagram/
practice: Majority Element | https://leetcode.com/problems/majority-element/
---
An `unordered_map` stores pairs of **key** and **value**, and finds a key at once, however many there are. Think of an array whose index can be anything: a word, a letter, a huge number.

```cpp
#include <unordered_map>
unordered_map<string, int> ages;
ages["Mia"] = 20;         // add or change
ages["Mia"]++;            // 21
ages.count("Bo");         // 0: not there
ages.size();              // 1
```

Looking up, adding and changing each take O(1) on average.

## Worked example

Which value appears more than once first, reading from the left?

```cpp
int firstRepeated(const vector<int>& nums) {
    unordered_map<int, int> count;
    for (int x : nums) count[x]++;      // round 1: count
    for (int x : nums) {                // round 2: look up
        if (count[x] > 1) return x;
    }
    return -1;
}
```

`count[x]++` works even for a new key, because `[]` creates it with the value `0`.

**Count first, then ask** is the pattern. When a question says "how often", "most common" or "appears once", start here.

## Two warnings

- `m[key]` creates the key even if you only wanted to look. To test for a key, use `m.count(key)`.
- The order of a loop over the map is not defined. To visit the pairs, write `for (auto& [key, value] : m)`, and if the order matters, loop over the original input instead.

## How can it be so fast?

The map keeps a row of **buckets**. A **hash function** turns the key into a large number, and the remainder of the division by the number of buckets says where the pair belongs. To find a key, it computes the bucket again and looks only there. It never walks through all the keys.

Two different keys can land in the same bucket. That is a **collision**, and then the map compares the few keys inside. When too many pairs have gathered, it makes more buckets and spreads everything out again. That is called **rehashing**.

With bad luck, everything lands in one bucket, and a lookup takes O(n). So the exact statement is: O(1) **on average**, O(n) in the worst case. Interviewers like to hear both.

## The most important calls

```cpp
unordered_map<string, int> stock = {{"apple", 3}, {"pear", 5}};
stock["plum"] = 2;                    // add, or replace
stock.erase("pear");                  // remove
bool known = stock.contains("kiwi");  // since C++20; same idea as count
int n = stock.at("apple");            // throws if the key is missing

auto it = stock.find("apple");
if (it != stock.end()) {
    cout << it->first << " " << it->second;   // key and value
}
```

`find` gives you an iterator to the pair. This looks up only once, while `count` followed by `[]` looks up twice. Both are O(1), so choose the version you can read more easily.

On a `const` map, `[]` does not compile, because it might add something. Use `find` or `at` there.

## Following the example

For `4 7 4 7 7`, round 1 builds `{4: 2, 7: 3}`. Round 2 starts from the left again. The first value, 4, has a count above 1, so the function returns 4.

Why two rounds? In the first one you cannot know yet what is still to come. Two rounds one after the other are O(n + n), which is still O(n).

## Map or plain vector?

If the keys are small whole numbers, a vector is simpler and faster:

```cpp
vector<int> letterCounts(const string& s) {
    vector<int> count(26, 0);
    for (char c : s) count[c - 'a']++;     // only for small letters
    return count;
}
```

Use a map if the keys are large, negative, or not numbers at all.

## What can be a key?

Numbers, characters, strings and pointers work at once. A `pair` or a `vector` does not work in an `unordered_map`, because there is no ready-made hash function for it. Either build a string from it, such as `to_string(r) + "," + to_string(c)`, or use the sorted `map`, which only needs `<`.
