#include <vector>
using namespace std;

Node* build(const vector<int>& nums) {
    Node* first = nullptr;
    Node* last = nullptr;
    for (int x : nums) {
        Node* node = new Node{x, nullptr};
        if (first == nullptr) first = node;
        else last->next = node;
        last = node;
    }
    return first;
}

void destroy(Node* first) {
    while (first != nullptr) {
        Node* rest = first->next;
        delete first;
        first = rest;
    }
}
