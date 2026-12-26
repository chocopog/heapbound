---
title: The haunted recorder
kind: fix
hint: Look for a limit that is off by one, for memory that nobody gives back, and for a missing promise.
hint: Use count == capacity to refuse, add a destructor with delete[], and make sum a const method.
---
A `Recorder` stores up to `capacity` values in a heap array. `add` returns `false` when it is full. The class has three bugs. Fix them, and keep `new`.
