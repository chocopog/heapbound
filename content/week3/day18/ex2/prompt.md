---
title: The forgotten array
kind: fix
hint: The result is right, but the memory is not given back on every way out, and one delete has the wrong form.
hint: Write delete[] copy; before both return statements.
---
`isMirrored` makes a reversed copy and compares it with the original. Its answers are right, but the memory handling is not. Fix it, and keep `new`.
