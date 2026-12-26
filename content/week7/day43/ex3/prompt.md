---
title: Mirror word, recursively
kind: gap
hint: When is there nothing left to compare?
hint: If left >= right, return true. If the outer characters match, return mirror(s, left + 1, right - 1).
---
Return true if the part of `s` from `left` to `right` reads the same in both directions. The outer characters are compared, and the call takes care of the inside.
