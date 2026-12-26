---
title: Printer
kind: write
hint: The queue has to remember two things per job. What can hold two values?
hint: Use queue<pair<int, int>> with {job, pages left}.
---
Write this function:

```cpp
vector<int> printOrder(const vector<int>& pages, int limit)
```

Print jobs wait in a queue. `pages[i]` is the number of pages in job `i`. The printer takes the first job and prints up to `limit` pages of it. If pages are left, the job goes to the back of the queue. Return the job numbers in the order they finish.

For pages `3 1 2` and limit `2`: job 0 has one page left and goes back, job 1 finishes, job 2 finishes, job 0 finishes. Return `1 2 0`.
