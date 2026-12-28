**The idea:** a `char` is stored as a number, but the character `'1'` is not stored as 1. It's stored as 49. The original code added up those codes, so `a1b2` gave 49 + 50 = 99 instead of 3.

**Why `c - '0'` works:** the digits have codes in a row:

| character | '0' | '1' | '2' | ... | '9' |
|---|---|---|---|---|---|
| code | 48 | 49 | 50 | ... | 57 |
| `c - '0'` | 0 | 1 | 2 | ... | 9 |

Subtracting the code of `'0'` tells you how far along the row you are, and that's the digit's value. You never have to remember the 48.

**Why the range check works:** for the same reason, `c >= '0' && c <= '9'` is true for digits and nothing else. `isdigit(c)` from `<cctype>` is a ready-made version.

**Remember:** `c - '0'` turns a digit into its value, and `c - 'a'` turns a small letter into a position from 0 to 25. To go back, add and convert: `char('0' + 7)` is `'7'`.

**Cost:** O(n) time, O(1) memory.
