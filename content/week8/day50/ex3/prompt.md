---
title: Score board
kind: write
hint: You need the order, but also each player's original position. Which two values belong together?
hint: Sort pairs {score, index} from high to low. Then write the label for place p into result[index].
---
Write this function:

```cpp
vector<string> ranks(const vector<int>& scores)
```

All scores are different. Return a label for each player, in the input order. The best gets `gold`, the second `silver` and the third `bronze`. Everyone else gets their place as a number, such as `4`.

For `10 3 8 9 4` the answer is `gold 5 bronze silver 4`.
