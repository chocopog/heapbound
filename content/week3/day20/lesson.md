---
title: Inheritance and virtual
topic: Base classes, override, abstract classes
---
Sometimes several classes are variations of one idea. A dog and a cat are both animals. **Inheritance** lets you write the common part once.

```cpp
class Animal {
public:
    explicit Animal(const string& n) : name(n) {}
    string getName() const { return name; }
private:
    string name;
};

class Dog : public Animal {              // a Dog is an Animal
public:
    explicit Dog(const string& n) : Animal(n) {}   // build the base first
    string trick() const { return getName() + " rolls over"; }
};
```

`Animal` is the **base class** and `Dog` the **derived class**. A `Dog` has everything an `Animal` has, plus its own additions. The base part is built first and destroyed last.

A derived class cannot reach the `private` members of its base. `protected` sits in between: open for derived classes, closed for everyone else.

## One call, many behaviours

A pointer or reference to the base may point to any derived object. Now the question is which method runs. By default, the **type of the pointer** decides. With `virtual`, the **real object** decides:

```cpp
class Shape {
public:
    virtual ~Shape() = default;
    virtual int area() const = 0;        // every shape must answer this
    void print() const { cout << "area " << area() << "\n"; }
};

class Square : public Shape {
public:
    explicit Square(int s) : side(s) {}
    int area() const override { return side * side; }
private:
    int side;
};

class Rectangle : public Shape {
public:
    Rectangle(int w, int h) : width(w), height(h) {}
    int area() const override { return width * height; }
private:
    int width, height;
};
```

## Worked example

```cpp
int largestArea(const vector<unique_ptr<Shape>>& shapes) {
    int best = 0;
    for (const auto& shape : shapes) {
        best = max(best, shape->area());    // the right area() each time
    }
    return best;
}
```

```cpp
vector<unique_ptr<Shape>> shapes;
shapes.push_back(make_unique<Square>(3));
shapes.push_back(make_unique<Rectangle>(2, 8));
largestArea(shapes);                        // 16
```

This is **polymorphism**. `largestArea` knows nothing about squares. If you add a `Triangle` tomorrow, this function works without a change. Without it, you would need a long chain of `if` that has to grow with every new shape.

## The words, one by one

- **`virtual`** in the base: derived classes may replace this method.
- **`= 0`**: a **pure virtual** method, without a body. The class is now **abstract**: you cannot create a plain `Shape`, only things derived from it.
- **`override`** in the derived class: "I mean to replace a base method". If the signature does not match exactly, for example because you forgot `const`, the compiler complains. Without `override` you would silently get a second, unrelated method. Always write it.
- **`virtual ~Shape() = default;`**: needed as soon as someone deletes an object through a base pointer. Otherwise the behaviour is undefined, and the derived part is usually never cleaned up. The rule: **a class with virtual methods gets a virtual destructor.**

## How it works inside

Compilers normally give each class with virtual methods a small table with the addresses of its methods, the **vtable**. Each object carries a hidden pointer to the table of its real class, and a virtual call looks up the address there. The cost is usually tiny.

## Slicing

Polymorphism needs a pointer or a reference. If you copy a derived object into a base **variable**, only the base part fits, and the rest is cut off:

```cpp
class Base {
public:
    virtual ~Base() = default;
    virtual int id() const { return 1; }
};
class Derived : public Base {
public:
    int id() const override { return 2; }
};
int demo() {
    Derived d;
    Base b = d;          // sliced: b is a plain Base
    const Base& r = d;   // fine: still the Derived object
    return b.id() * 10 + r.id();   // 12
}
```

For the same reason a `vector` of plain base objects cannot hold derived ones. Use a vector of `unique_ptr`, as above.

## Calling the base version

Inside an override, `Animal::describe()` would run the version of the base class. Use it to add something instead of replacing everything.

## Is-a or has-a?

Inherit only if the sentence "a square **is a** shape" makes sense. A car **has an** engine, so the engine is a member, not a base class. When in doubt, use a member. That is called **composition**, and it keeps classes easier to change.

## The four words for an interview

- **Encapsulation:** private data behind public methods.
- **Abstraction:** showing what something does, not how.
- **Inheritance:** building a class on top of another.
- **Polymorphism:** one call, and the real object decides what happens.
