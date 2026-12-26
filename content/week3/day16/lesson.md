---
title: Constructors and const methods
topic: Initializer lists, const, operators
practice: Design an Ordered Stream | https://leetcode.com/problems/design-an-ordered-stream/
---
An object should be usable from its first moment. A **constructor** is a special method that runs when an object is created. It has the name of the class and no return type.

## Worked example

```cpp
class Rectangle {
public:
    Rectangle(int w, int h) : width(w), height(h) {
        if (width < 0) width = 0;
        if (height < 0) height = 0;
    }
    int area() const { return width * height; }

private:
    int width;
    int height;
};
```

```cpp
Rectangle r(4, 5);
Rectangle s{2, 3};      // braces work too
r.area();               // 20
// Rectangle t;         // does not compile: needs two values
```

The part after the colon, `: width(w), height(h)`, is the **member initializer list**. It gives the members their first values, before the body `{ }` runs.

## Why not assign in the body?

You could write `width = w;` in the body. For an `int` it makes no difference. But some members **cannot** be assigned later: a `const` member, a reference, or an object without a default constructor. The list always works, so make it your habit.

Members are initialized in the order in which they are **declared in the class**, not in the order of the list. Write both in the same order, and nothing can surprise you.

## The same name twice

If the parameter is called like the member, the parameter wins inside the body:

```cpp
class Box {
public:
    explicit Box(int size) { size = size; }   // BUG: the parameter gets itself
private:
    int size = 0;                             // never touched
};
```

In the initializer list, `size(size)` does work: outside the brackets it is the member, inside them it is the parameter. In a body you would write `this->size = size`.

## Several constructors

A class can have more than one constructor, as long as the parameters differ. That is **overloading**, and it works for all functions.

```cpp
class Timer {
public:
    Timer() : seconds(60) {}                  // default constructor
    explicit Timer(int s) : seconds(s) {}
    int left() const { return seconds; }
private:
    int seconds;
};
```

- A constructor without parameters is the **default constructor**. It runs for `Timer t;`.
- If you write no constructor at all, the compiler makes an empty one. As soon as you write any, that gift is gone.
- `explicit` forbids silent conversions. Without it, `Timer t = 5;` would compile. Put it on constructors with one parameter.

An `int` member without a first value contains **garbage**. Always give one, in the list or right at the declaration: `int count = 0;`.

## const methods

The `const` after `area()` is a promise: **this method does not change the object**. The compiler checks it, and it matters more than it seems:

```cpp
void show(const Rectangle& r) {
    cout << r.area() << "\n";   // allowed only because area is const
}
```

Through a `const&` you may call const methods only. If you forget the `const` on `area`, this function does not compile. The rule: **every method that only looks gets a `const`.**

## Your own operators

You can teach your class to work with `+`, `==`, `<` and others. An operator is just a method with a special name:

```cpp
class Money {
public:
    explicit Money(int c) : cents(c) {}
    Money operator+(const Money& other) const { return Money(cents + other.cents); }
    bool operator==(const Money& other) const { return cents == other.cents; }
    int inCents() const { return cents; }
private:
    int cents;
};
```

`a + b` now means `a.operator+(b)`. The left side is the object itself, and the right side is the parameter. `private` protects against other **classes**, not other objects, so `other.cents` is allowed here.

The operator returns a **new** object and changes neither side. That is what people expect: after `3 + 4`, the 3 is still a 3.

## static members

A member marked `static` belongs to the class as a whole and exists only once. You reach it through the class name and `::`, without an object. You have used one already: `string::npos`.
