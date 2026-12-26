---
title: Grids
topic: vector of vectors, rows and columns
practice: Matrix Diagonal Sum | https://leetcode.com/problems/matrix-diagonal-sum/
practice: Transpose Matrix | https://leetcode.com/problems/transpose-matrix/
---
A grid is a vector whose elements are vectors. Each inner vector is one row.

```cpp
vector<vector<int>> grid = {{1, 2, 3},
                            {4, 5, 6}};
grid[1][2];               // row 1, column 2: 6
int rows = grid.size();
int cols = grid[0].size();
vector<vector<int>> zeros(3, vector<int>(4, 0));  // 3 rows, 4 columns
```

Read `grid[r][c]` as "row first, then column". Naming the indexes `r` and `c` instead of `i` and `j` prevents most mix-ups.

## Worked example

Add up each row.

```cpp
vector<int> rowSums(const vector<vector<int>>& grid) {
    vector<int> sums;
    for (const vector<int>& row : grid) {
        int sum = 0;                 // a fresh sum for every row
        for (int x : row) sum += x;
        sums.push_back(sum);
    }
    return sums;
}
```

Look at where `sum` is created. **Inside** the outer loop it starts again for each row. Outside, it would keep growing.

## Walking down a column

The outer loop decides what you visit first. To go column by column, put `c` outside:

```cpp
for (int c = 0; c < cols; c++)
    for (int r = 0; r < rows; r++)
        // visit grid[r][c]
```

In the test input, a grid starts with its number of rows, followed by one line per row.

## Making and changing grids

```cpp
int rows = 3, cols = 4;
vector<vector<int>> grid(rows, vector<int>(cols, 0));
grid[2][3] = 7;                 // last row, last column
grid.push_back({1, 2, 3, 4});   // one more row
vector<int> first = grid[0];    // a copy of the first row
```

Read the first line from the inside out: a row is `vector<int>(cols, 0)`, and the grid has `rows` of them.

The inner vectors do not have to be equally long. If you are not sure, ask each row for its own `size()`. And if a grid can be empty, check that before you touch `grid[0]`.

## Neighbours in a grid

Many tasks look at the cells around `(r, c)`. Do not write four nearly equal blocks. Put the steps into a small table:

```cpp
int sumAround(const vector<vector<int>>& grid, int r, int c) {
    int rows = grid.size(), cols = grid[0].size();
    vector<pair<int, int>> steps = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int sum = 0;
    for (auto [dr, dc] : steps) {
        int nr = r + dr, nc = c + dc;
        if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;   // outside
        sum += grid[nr][nc];
    }
    return sum;
}
```

`pair` comes in two days: it holds two values. Look at the order here: **first check whether you are inside the grid, then read.** The other way round is a crash at the border.

## Picture the index

Draw the grid once and write `r,c` into each cell. Then you can see the rules:

```
0,0  0,1  0,2
1,0  1,1  1,2
2,0  2,1  2,2
```

- Same row: `r` is equal. Same column: `c` is equal.
- From the top left to the bottom right, `r - c` is constant.
- From the top right to the bottom left, `r + c` is constant.

## One number for a cell

Sometimes a cell needs a single number, for example as a key. Count row by row: `id = r * cols + c`. The way back is `r = id / cols` and `c = id % cols`. It is the same arithmetic as hours and minutes on day 1.

## How much work is it?

Visiting every cell takes `rows * cols` steps. You cannot do better if every cell matters. For a grid with 1000 by 1000 cells, that is a million steps, which is fast.

Going through it row by row is usually faster than column by column, even though the number of steps is the same. The values of one row lie next to each other in memory, and the processor loads neighbours together.

## Common mistakes

- `grid[c][r]`: the crash comes only when the grid is not square. So always test with a grid that has **different** numbers of rows and columns.
- The same loop variable for both loops.
- `vector<vector<int>> grid;` and then `grid[0][0] = 1`. There is no row 0 yet.
