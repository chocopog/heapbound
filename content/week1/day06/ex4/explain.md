**The idea:** don't remove anything. Build a new string and add only the characters you want to keep.

For `banana` without `a`: keep b, skip a, keep n, skip a, keep n, skip a, which gives `bnn`.

**Why not erase from the original?** First, `s` is a `const` reference, so you aren't allowed to change it. But even with a copy, erasing inside a loop has two problems:

- **It's easy to skip a character.** After erasing at index `i`, the next character slides into position `i`. If you then do `i++`, you jump over it. With `aab`, the second `a` would survive.
- **It's slower.** Every erase shifts all the characters after it, so many erases can add up to O(n²).

Adding to the end of a string is cheap, so building a new one stays O(n).

**Remember:** "remove the things I don't want" is often easier as "collect the things I do want".

**Cost:** O(n) time, and O(n) memory for the new string.
