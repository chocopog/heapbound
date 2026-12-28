**The idea:** look at each character once and ask a yes/no question: is it one of the five vowels? Storing the answer in a `bool` keeps the long test away from the counting, so both are easy to read.

**The classic mistake:** in English you'd say "c is a or e or i", so it's tempting to write:

```cpp
bool vowel = c == 'a' || 'e' || 'i';   // always true!
```

C++ reads that as `(c == 'a') || ('e') || ('i')`. The char `'e'` is the number 101, and any number that isn't 0 counts as true. So *every* letter would be a vowel. Each part needs its own `c ==`.

**A shorter way:** put the vowels in a string and search it:

```cpp
bool vowel = string("aeiou").find(c) != string::npos;
```

`find` returns `string::npos` when it finds nothing. This is easier to extend with more letters, while the `||` version shows more clearly what happens. Both are fine.

**Cost:** O(n) time, because each character needs at most 5 comparisons. O(1) memory.
