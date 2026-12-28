**The idea:** there are only two situations where something has to change: `value` is too small, or it's too big. Each gets one `if`. When neither is true, nothing happens, which is exactly what "stays the same" means.

With `low = 0` and `high = 10`:

| value before | first `if` | second `if` | value after |
|---|---|---|---|
| -5 | becomes 0 | no | 0 |
| 7 | no | no | 7 |
| 25 | no | becomes 10 | 10 |

**Why there's no `return`:** `value` is a reference, so the assignment already changes the caller's variable. Without the `&` you'd only change a copy, and the caller would see nothing.

**Can both ifs run?** No, as long as `low` isn't bigger than `high`. After the first one, `value` equals `low`, which isn't above `high`. So `else if` would work just as well.

**Another way:** `value = max(low, min(value, high));` does the same in one line, using `<algorithm>`. It's shorter, but harder to read at first.

**Cost:** O(1) time and memory.
