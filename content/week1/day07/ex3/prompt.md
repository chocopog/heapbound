---
title: Push zeros right
kind: write
hint: Keep an index called place: where the next non-zero value should go.
hint: First copy all non-zero values forward to a[place++]. Then fill the rest with zeros.
---
Write this function:

```cpp
void pushZeros(int a[], int n)
```

Move every `0` to the end of the array, in place. The other values keep their order. `0 4 0 7` becomes `4 7 0 0`.
