**The idea:** a mirror word has the same first and last character, the same second and second-to-last, and so on. Two indexes start at the ends and move inwards. One pair that differs is enough to say no.

- `level`: l and l match, e and e match, the middle v has no partner, so it's true.
- `lemon`: l and n differ, so it's false straight away.

**Why `return true` comes after the loop:** a matching pair doesn't prove anything yet, because a later one could still differ. You only know the answer is yes once *all* pairs matched.

**Why `int(s.size()) - 1`?** `size()` gives an unsigned number, one that can't be negative. For an empty string, `s.size() - 1` is therefore not -1 but a gigantic number. Converting to `int` first gives a real -1. Then `left < right` is false, the loop never runs, and you get `true`, as the task asks.

**Compared with reversing:** you could build a reversed copy and compare it with `s`. It's correct and short, but it needs O(n) extra memory and always processes the whole string, even if the first pair already differs.

**Cost:** O(n) time, O(1) memory. It's the same two-pointer pattern as reversing an array.
