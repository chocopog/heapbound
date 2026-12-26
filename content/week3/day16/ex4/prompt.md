---
title: A clock on the wall
kind: write
hint: Store one number: the minutes since midnight. Then add is a single line with %.
hint: For text(), compute hours and minutes. If a number is below 10, put "0" in front of to_string.
---
Write this class:

```cpp
class Clock {
public:
    Clock(int hours, int minutes);
    void add(int minutes);
    string text() const;
    bool operator==(const Clock& other) const;
};
```

A `Clock` shows a time of day from `00:00` to `23:59`, and the constructor gets a valid time. `add` moves it forward by 0 or more minutes. After `23:59` comes `00:00`. `text` returns the time with two digits each, such as `07:05`. Two clocks are equal if they show the same time.
