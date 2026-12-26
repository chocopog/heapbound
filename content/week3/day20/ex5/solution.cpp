#include <algorithm>
#include <memory>
#include <vector>
using namespace std;

class Discount {
public:
    virtual ~Discount() = default;
    virtual int apply(int price) const = 0;
};

class PercentOff : public Discount {
public:
    explicit PercentOff(int percent) : percent(percent) {}
    int apply(int price) const override { return price - price * percent / 100; }

private:
    int percent;
};

class AmountOff : public Discount {
public:
    explicit AmountOff(int amount) : amount(amount) {}
    int apply(int price) const override { return max(0, price - amount); }

private:
    int amount;
};

int finalPrice(int price, const vector<unique_ptr<Discount>>& discounts) {
    for (const auto& discount : discounts) price = discount->apply(price);
    return price;
}
