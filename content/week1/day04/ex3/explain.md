**The idea:** `quotient` and `rest` are references, so assigning to them writes straight into the caller's variables. That's how one function can hand back two answers.

```cpp
int q, r;
divide(17, 5, q, r);   // now q is 3 and r is 2
```

Nothing is returned (the function is `void`), yet `q` and `r` have changed.

**Why `/` and `%` belong together:** with two ints, `/` drops the fraction and `%` gives what is left over. Together they always rebuild the original number:

`a == quotient * b + rest`, here `17 == 3 * 5 + 2`

**Watch out:** the function's signature doesn't tell the caller that the old values of `q` and `r` will be overwritten. The call `divide(17, 5, q, r)` looks the same as if they were copies, so good parameter names matter.

**Cost:** O(1) time and memory.
