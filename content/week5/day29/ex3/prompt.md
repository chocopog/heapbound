---
title: Lunch line
kind: gap
hint: refused counts how many students in a row said no. What happens to it after someone eats?
hint: If line.front() == pile[next]: pop, next++, refused = 0. Otherwise move the front to the back and refused++.
---
Each student wants sandwich type 0 or 1. The sandwiches are a pile, and `pile[0]` is on top. If the student in front likes the top sandwich, they take it and leave. Otherwise they go to the back. When nobody wants the top one, it stops. Return how many students are left without food.
