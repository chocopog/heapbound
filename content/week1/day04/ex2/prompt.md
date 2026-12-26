---
title: The swap that loses a value
kind: fix
hint: Two separate problems: nothing changes outside, and one value gets lost.
hint: Make all three parameters references, and save a before you overwrite it.
---
`rotate3` should move three values one place to the left: `a` gets the old `b`, `b` gets the old `c`, and `c` gets the old `a`. Fix it.
