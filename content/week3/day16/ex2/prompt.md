---
title: The garden without a size
kind: fix
hint: The first problem is a promise that is missing: the tests use a const Garden.
hint: Put const after both parameter lists. Then use an initializer list, because width = width only assigns the parameter to itself.
---
`Garden` should remember its width and length. The tests create a `const Garden`, and that does not even compile. Once it does, the results are still wrong. Fix both problems.
