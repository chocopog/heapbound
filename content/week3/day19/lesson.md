---
title: Destructors and unique_ptr
topic: RAII, copying, moving, exceptions
practice: Design Linked List | https://leetcode.com/problems/design-linked-list/
---
Yesterday you had to remember every `delete`. Today the compiler remembers for you.

## The destructor

A **destructor** runs automatically when an object dies. Its name is `~` plus the class name. It has no parameters and no return type.

```cpp
class Buffer {
public:
    explicit Buffer(int n) : size(n), data(new int[n]()) {}
    ~Buffer() { delete[] data; }

    Buffer(const Buffer&) = delete;              // see below
    Buffer& operator=(const Buffer&) = delete;

    int& at(int i) { return data[i]; }
    int length() const { return size; }

private:
    int size;
    int* data;
};
```

```cpp
{
    Buffer b(100);
    b.at(3) = 7;
}                    // b dies here, and the array is freed
```

When does an object die? A local one dies at the end of its block, in **reverse order** of creation. A heap object dies at `delete`. Members die together with the object they belong to.

## RAII

**Take something in the constructor and give it back in the destructor.** This idea is called RAII, "resource acquisition is initialization", and it is the most important idea in C++. It works for memory, files, locks and connections. An early `return` can no longer cause a leak, because the destructor runs on every way out. `vector`, `string` and file streams all work like this.

## The copy trap

If you write nothing, C++ copies an object member by member. For `Buffer` that would copy the **pointer**, not the array:

1. `Buffer b = a;` gives you two objects with the same array.
2. `b` dies and deletes the array.
3. `a` dies and deletes it **again**. Crash.

So there is the **rule of three**. If you need one of these, you need all three: the destructor, the copy constructor and the copy assignment. You have two ways out.

**Forbid copying** with `= delete`, as above. Or **copy properly**, with an array of its own:

```cpp
class Copyable {
public:
    explicit Copyable(int n) : size(n), data(new int[n]()) {}
    ~Copyable() { delete[] data; }

    Copyable(const Copyable& other) : size(other.size), data(new int[other.size]) {
        for (int i = 0; i < size; i++) data[i] = other.data[i];
    }
    Copyable& operator=(const Copyable& other) {
        if (this == &other) return *this;     // a = a must be harmless
        int* fresh = new int[other.size];
        for (int i = 0; i < other.size; i++) fresh[i] = other.data[i];
        delete[] data;                        // drop the old array
        data = fresh;
        size = other.size;
        return *this;
    }

private:
    int size;
    int* data;
};
```

The copy **constructor** builds a new object: `Copyable b = a;`. The copy **assignment** replaces the content of an existing one: `b = a;`. That is why only the second has something old to delete.

## unique_ptr

Even better is to write no destructor at all. A `unique_ptr` from `<memory>` owns one heap object and deletes it when it dies.

```cpp
unique_ptr<int> p = make_unique<int>(42);
cout << *p;                       // used like a pointer
if (p) cout << "not null";
unique_ptr<int> q = std::move(p); // hand over: q owns it, p is null
// unique_ptr<int> r = q;         // does not compile: only one owner
```

`make_unique<Type>(...)` replaces `new`, and `delete` disappears. `p.get()` lends out a normal pointer without giving up ownership.

`std::move` says "you may take the insides of this". The object it was taken from stays valid, but do not rely on what is in it. A `vector` can be moved as well, and that takes one step, however long it is. When you `return` a local variable, this happens by itself.

There is also `shared_ptr`, made with `make_shared`. It counts its owners, and the last one deletes the object. Use it only if there really are several owners.

**The order to try:** a plain variable or `vector` first, then `unique_ptr`, then `shared_ptr`, and `new` last. With the first three you need none of the three special methods. That is called the **rule of zero**.

## Exceptions

A function that cannot do its job may **throw**:

```cpp
int safeDivide(int a, int b) {
    if (b == 0) throw invalid_argument("division by zero");
    return a / b;
}
```

```cpp
try {
    cout << safeDivide(1, 0);
} catch (const exception& e) {
    cout << "Error: " << e.what();
}
```

`throw` leaves function after function until a matching `catch` is found. On the way, all local objects are destroyed properly, so RAII classes do not leak even then. Throw for things that should not happen, not for ordinary results such as "not found".
