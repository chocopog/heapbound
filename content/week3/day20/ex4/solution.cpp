#include <string>
using namespace std;

class Hourly : public Employee {
public:
    Hourly(const string& name, int rate, int hours) : Employee(name), rate(rate), hours(hours) {}
    int pay() const override {
        int extra = hours > 40 ? hours - 40 : 0;
        return rate * (hours + extra);
    }

private:
    int rate;
    int hours;
};

class Salaried : public Employee {
public:
    Salaried(const string& name, int yearly) : Employee(name), yearly(yearly) {}
    int pay() const override { return yearly / 12; }

private:
    int yearly;
};
