---
title: Staircase of coins
kind: gap
hint: Here you want the last yes: the largest k that is still affordable.
hint: If mid rows are affordable, store mid in best and set low = mid + 1. Otherwise high = mid - 1.
---
You build a staircase: row 1 has one coin, row 2 has two, and so on. Return how many **complete** rows you can build with `n` coins. The first `k` rows need `k * (k + 1) / 2` coins.
