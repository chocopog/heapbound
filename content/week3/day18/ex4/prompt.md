---
title: Exactly enough room
kind: write
hint: You have to know the size before you call new. So go through the values twice.
hint: First count the even values and store that in count. If it is 0, return nullptr. Then new int[count], and fill it with a separate write index.
---
Write this function:

```cpp
int* evens(const int* a, int n, int& count)
```

Return a new heap array with only the even values, in the same order. It must have **exactly** the size you need. Store that size in `count`. If there are no even values, set `count` to 0 and return `nullptr`.

Do not use `vector`. The caller deletes the array.
