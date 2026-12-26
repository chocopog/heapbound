---
title: Zip two words
kind: gap
hint: One loop can cover the longer word, if you check each index before using it.
hint: If i < a.size(), add a[i]. Then the same for b.
---
Take letters in turn from `a` and `b`, starting with `a`. When one word ends, add the rest of the other. `abc` and `xy` give `axbyc`.
