---
title: Row by row
kind: write
hint: Use the queue loop from the lesson. Where does one row begin and end?
hint: At the start of each row, set best to q.front()->val. Update it for every node of the row, and push it after the inner loop.
---
Write this function:

```cpp
vector<int> largestPerRow(TreeNode* root)
```

Return the largest value of each row, from top to bottom. For `1 3 2 5 3 # 9` the answer is `1 3 9`. An empty tree gives an empty vector.
