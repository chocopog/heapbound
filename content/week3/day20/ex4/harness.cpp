#include <string>
class Employee {
public:
    explicit Employee(const std::string& name) : name(name) {}
    virtual ~Employee() = default;
    virtual int pay() const = 0;
    std::string getName() const { return name; }

private:
    std::string name;
};
#include "solution.cpp"
#include "harness.h"
#include <memory>

// Input: such as "hourly Mia 20 38 salaried Bo 36000".
int main() {
    std::vector<std::unique_ptr<Employee>> staff;
    std::string kind, name;
    while (std::cin >> kind >> name) {
        int a = 0, b = 0;
        std::cin >> a;
        if (kind == "hourly") {
            std::cin >> b;
            staff.push_back(std::make_unique<Hourly>(name, a, b));
        } else {
            staff.push_back(std::make_unique<Salaried>(name, a));
        }
    }
    for (const auto& person : staff) std::cout << person->getName() << " " << person->pay() << "\n";
}
