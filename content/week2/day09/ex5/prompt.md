---
title: Flip the grid
kind: write
hint: First create a result of the right shape: cols rows, each with rows values.
hint: Then for every cell: result[c][r] = grid[r][c].
---
Write this function:

```cpp
vector<vector<int>> transpose(const vector<vector<int>>& grid)
```

Rows become columns. The value at row `r`, column `c` moves to row `c`, column `r`. A grid with 2 rows and 3 columns becomes one with 3 rows and 2 columns.
