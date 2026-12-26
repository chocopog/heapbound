---
title: One sword, one owner
kind: gap
hint: A unique_ptr cannot be copied. Hand it over with std::move, in both directions.
hint: weapon = std::move(next); in equip, and return std::move(weapon); in drop.
---
This struct is already defined: `struct Weapon { int power; };`

A `Hero` owns at most one weapon. Complete the methods:

- `equip` takes over the weapon. An old one is destroyed.
- `drop` gives the weapon to the caller. Afterwards the hero has none.
- `attack` returns the power of the weapon, or 1 without a weapon.
