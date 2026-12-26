---
title: Happy children
kind: write
hint: Which child is easiest to please, and what is the smallest cookie you should give them?
hint: Sort both. Walk through the cookies: if the current one is big enough for the current child, move on to the next child.
---
Write this function:

```cpp
int happy(vector<int> wishes, vector<int> cookies)
```

Child `i` is happy with a cookie of size `wishes[i]` or larger. Each child gets at most one cookie. Return the largest number of children you can make happy.
