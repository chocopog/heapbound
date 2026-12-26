struct Node {
    int value;
    Node* next;
};
#include "solution.cpp"
#include "harness.h"

int main() {
    Node* first = build(read<std::vector<int>>());
    int shown = 0;
    for (Node* node = first; node != nullptr && shown < 1000; node = node->next, shown++) {
        std::cout << node->value << " -> ";
    }
    std::cout << "nullptr\n";
    destroy(first);
    std::cout << "destroyed\n";
}
