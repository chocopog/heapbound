#include "solution.cpp"
#include "harness.h"
#include <memory>

// Input: tickets, such as "adult child group 4".
int main() {
    std::vector<std::unique_ptr<Ticket>> tickets;
    std::string kind;
    while (std::cin >> kind) {
        if (kind == "adult") {
            tickets.push_back(std::make_unique<Ticket>());
        } else if (kind == "child") {
            tickets.push_back(std::make_unique<ChildTicket>());
        } else {
            int people = 0;
            std::cin >> people;
            tickets.push_back(std::make_unique<GroupTicket>(people));
        }
    }
    for (const auto& ticket : tickets) print(ticket->price());
}
