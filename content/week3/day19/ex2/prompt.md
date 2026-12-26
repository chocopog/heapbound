---
title: The shared array
kind: fix
hint: Which two members does the compiler write for you if you do not, and what do they do with a pointer?
hint: Add a copy constructor and a copy assignment. Both make a new array and copy the values. The assignment also deletes the old array, but only after checking for a = a.
---
A `Scores` object owns a heap array. After copying one, both objects share the same array, and the program crashes. Follow the rule of three: a copy must get **its own array**. Keep `new` and `delete`.
