**The idea:** you can't tell whether a value is above the average until you know the average, and that needs every value. So you go through the array twice: once to add up, once to count.

For `1 2 3 10`, the first loop gives 16, so the average is 16 / 4 = 4. The second loop finds only 10 above 4, so the answer is 1.

**Why `double(sum) / n`?** Dividing an int by an int throws the fraction away. Take `-1 -2`: the real average is -1.5, and -1 is above it, so the answer is 1. But `-3 / 2` gives `-1` in C++, and nothing is above that, so you'd get 0. Converting `sum` *before* dividing keeps the fraction. `double(sum / n)` is too late, because the fraction is already gone.

**Aren't two loops slow?** No. Two loops one after the other take n + n steps, which is still O(n). It's a loop *inside* a loop that gives n × n. That's the trap here: recalculating the average for each value would be O(n²).

**Cost:** O(n) time, O(1) memory.
