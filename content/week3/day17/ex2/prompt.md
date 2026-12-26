---
title: Only the arrows moved
kind: fix
hint: a and b are copies of two addresses. What does a = b change, and who can see it?
hint: Swap the targets: int saved = *a; *a = *b; *b = saved;
---
`exchange` gets the addresses of two variables and should swap their values. Nothing changes for the caller. Fix it.
