#include "solution.cpp"
#include "harness.h"
#include <memory>

static_assert(std::is_abstract_v<Discount>, "Discount must be abstract");
static_assert(std::has_virtual_destructor_v<Discount>, "Discount needs a virtual destructor");

// Input: the price, then discounts, such as "200 percent 10 amount 30".
int main() {
    int price = 0, n = 0;
    std::cin >> price;
    std::vector<std::unique_ptr<Discount>> discounts;
    std::string kind;
    while (std::cin >> kind >> n) {
        if (kind == "percent") discounts.push_back(std::make_unique<PercentOff>(n));
        else discounts.push_back(std::make_unique<AmountOff>(n));
    }
    print(finalPrice(price, discounts));
}
