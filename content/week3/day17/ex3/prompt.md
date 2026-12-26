---
title: Search between two pointers
kind: gap
hint: Start a pointer at begin and move it with ++ until it equals end. Never look at *end.
hint: for (const int* p = begin; p != end; p++) if (*p == target) return p;
---
The values lie from `begin` up to, but not including, `end`. Complete `locate`: return a pointer to the first value equal to `target`, or `nullptr` if there is none.
