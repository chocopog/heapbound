---
title: An independent copy
kind: gap
hint: Returning a itself would not be a copy. You need a new place for n values.
hint: int* result = new int[n]; then copy value by value, and return result. Do not delete it here.
---
Complete `cloneArray`: return a **new** array on the heap with the same `n` values. The caller becomes the owner and will delete it with `delete[]`.
