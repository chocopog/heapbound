**The idea:** keep a character only if it differs from the last one you kept. The result remembers that character for you: it's `result.back()`.

With `aaabbca`:

| c | a | a | a | b | b | c | a |
|---|---|---|---|---|---|---|---|
| kept? | yes | no | no | yes | no | yes | yes |
| result | a | a | a | ab | ab | abc | abca |

The last `a` is kept, even though there was an `a` earlier. Only *neighbours* count as a repeat, so you never need to look further back than one character.

**Why check `empty()` first?** An empty string has no last character, so calling `back()` on it is undefined behaviour. `||` stops as soon as its left side is true, so for the first character `back()` is never called. If you swapped the two sides, it would be.

**Another way:** loop with an index and compare `s[i]` with `s[i - 1]`, treating `i == 0` as a special case. It's the same idea and just as fast.

**Cost:** O(n) time, and O(n) memory for the new string.
