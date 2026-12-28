**The idea:** in a reversed array, the first and last values trade places, then the second and second-to-last, and so on. Two indexes walk towards each other and swap as they go.

| Step | Array | Swapped |
|---|---|---|
| start | 1 2 3 4 5 | |
| left 0, right 4 | 5 2 3 4 1 | 1 and 5 |
| left 1, right 3 | 5 4 3 2 1 | 2 and 4 |
| left 2, right 2 | stop | the middle stays put |

**Why save a value first?** `a[left] = a[right];` overwrites the old `a[left]`. Without `saved`, both boxes would end up with the same value.

**Why stop in the middle?** If you kept going to the end of the array, you'd swap every pair a second time and get the original back.

**Compared with a second array:** copying the values backwards into a new array is also O(n) time, but needs O(n) extra memory. This way needs one spare variable, however long the array is.

**Later on:** `swap(a[left], a[right]);` from `<utility>` does those three lines for you. Two indexes moving towards each other is called the **two pointers** pattern, and you'll use it a lot.

**Cost:** O(n) time, O(1) memory.
