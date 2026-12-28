**The idea:** there are only 26 possible letters, so give each one its own counter. Count everything in one walk, then look for the biggest counter.

**How a letter finds its counter:** `c - 'a'` turns `'a'` into 0, `'b'` into 1, up to `'z'` into 25. That's a valid index into an array of 26.

For `banana`: a is counted 3 times, b once and n twice, so the answer is `a`.

**Why `= {}` matters:** it sets all counters to 0. Without it, they start with whatever happened to be in memory, and the counts are garbage.

**Why `>` and not `>=`?** It decides who wins a tie. The scan goes from a to z, and `>` only replaces the best if the new counter is *strictly* bigger, so the earlier letter stays. With `>=`, the later letter would win.

**Why `char('a' + best)`?** `'a' + best` is an `int`. Converting it back to `char` makes it a letter again.

**Compared with the direct way:** for each character, you could count how often it appears in the whole string. That needs no array, but takes O(n²). Here you go through the string just once.

**Cost:** O(n) time. The 26 counters never grow, so that's O(1) memory. Counting into an array like this comes back often in interview problems.
