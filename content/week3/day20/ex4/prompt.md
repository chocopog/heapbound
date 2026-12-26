---
title: Payday
kind: write
hint: Each class passes the name on to the base: : Employee(name), rate(rate), hours(hours)
hint: For the hours above 40, pay twice the rate: rate * 40 + 2 * rate * (hours - 40).
---
This abstract class is already defined. Do not define it again:

```cpp
class Employee {
public:
    explicit Employee(const string& name) : name(name) {}
    virtual ~Employee() = default;
    virtual int pay() const = 0;
    string getName() const { return name; }

private:
    string name;
};
```

Write two classes that are derived from it:

- `Hourly(const string& name, int rate, int hours)`: gets `rate` for each hour. Every hour above 40 counts double.
- `Salaried(const string& name, int yearly)`: gets a twelfth of the yearly salary. Integer division is fine.
