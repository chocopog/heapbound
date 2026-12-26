---
title: Where does it belong?
kind: fix
hint: Can the answer be nums.size()? Does the search ever consider it?
hint: Start with high = nums.size(), and make equal values answer "yes" with >=.
---
`insertPosition` should return the index at which `target` belongs in the sorted vector, in front of equal values. It goes wrong at the end of the vector and with equal values. Fix it.
