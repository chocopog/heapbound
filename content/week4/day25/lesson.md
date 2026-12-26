---
title: Grouping with maps
topic: Maps of vectors, choosing a key
practice: Group Anagrams | https://leetcode.com/problems/group-anagrams/
practice: Destination City | https://leetcode.com/problems/destination-city/
practice: Word Pattern | https://leetcode.com/problems/word-pattern/
---
The value in a map can be a whole container. A `unordered_map<string, vector<string>>` sorts things into labelled boxes.

```cpp
unordered_map<int, vector<string>> byLength;
byLength[3].push_back("cat");   // creates the box if needed
byLength[3].push_back("dog");
```

## Choose the key well

Two items belong in the same box if they have the same **key**. So the whole job is to find a key that is equal for exactly the items that belong together:

- Words of the same length: the key is the length.
- Words made of the same letters: the key is the sorted word.
- Numbers with the same last digit: the key is `x % 10`.

## Worked example

How large is the biggest group of words made of the same letters?

```cpp
int biggestFamily(const vector<string>& words) {
    unordered_map<string, int> size;
    int best = 0;
    for (const string& word : words) {
        string key = word;
        sort(key.begin(), key.end());   // "tea" -> "aet"
        size[key]++;
        best = max(best, size[key]);
    }
    return best;
}
```

You only need the size here, so a counter is enough. Store a vector only if you need the members.

## Keeping an order

Looping over an `unordered_map` gives the boxes in any order. If the output must follow the input, loop over the input again. If you want sorted keys, use `map` from `<map>`. It works the same way, but keeps its keys sorted and takes O(log n) per lookup.

## What [] does here

```cpp
unordered_map<string, vector<int>> marks;
marks["Mia"].push_back(2);
```

1. `marks["Mia"]` looks for the key. It is missing, so an **empty vector** is created.
2. `[]` gives back a reference to this vector.
3. `push_back` changes the vector inside the map.

Because it is a reference, `auto& mine = marks["Mia"];` lets you go on working without looking it up again. If you leave out the `&`, you change a copy.

## Getting the groups out

```cpp
vector<vector<string>> groupsByLength(const vector<string>& words) {
    unordered_map<int, vector<string>> boxes;
    for (const string& word : words) boxes[word.size()].push_back(word);
    vector<vector<string>> result;
    for (auto& [length, members] : boxes) result.push_back(members);
    return result;
}
```

The members inside a group stay in the order of the input. The order of the groups is not defined. If it matters, sort the result, or use `map` instead of `unordered_map`.

## Testing a key

A key is right if both of these are true. Check them with two examples each:

1. **Together means equal:** items that belong together have the same key.
2. **Apart means different:** items that do not belong together have different keys.

The second point is often forgotten. Suppose words with the same letters belong together, and you use the **sum** of the letter values as the key. Then `ad` and `bc` land in the same box, because 1 + 4 = 2 + 3. The key is too coarse. The other extreme is the word itself: too fine, as nothing is grouped at all.

If the key has several parts, put a separator between them. Without one, the pairs `1, 23` and `12, 3` both become `"123"`. With one, they are `"1,23"` and `"12,3"`.

## What does it cost?

Sorting a word with `k` letters costs O(k log k). For `n` words that makes O(n · k log k). If the words are long, you can count the 26 letters instead and use the counts as the key, which takes O(k) per word.

## A map of maps

Even a map can be a value:

```cpp
unordered_map<string, unordered_map<string, int>> sales;
sales["Berlin"]["tea"] += 3;
sales["Berlin"]["coffee"] += 1;
```

If this gets hard to read, a `struct` as the value is usually the better choice: `unordered_map<string, City>`.
