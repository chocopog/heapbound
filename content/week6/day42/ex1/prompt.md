---
title: The peak
kind: fix
hint: Ask each index: is it going down from here? The answers look like no no yes yes.
hint: If nums[mid] > nums[mid + 1], the peak is mid or further left, so mid must stay in the range.
---
`peak` receives values that first rise and then fall, all of them different from their neighbours. It should return the index of the largest value in O(log n). Fix it.
