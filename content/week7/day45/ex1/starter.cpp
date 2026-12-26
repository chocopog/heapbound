#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
};

void show(ListNode* node) {
    for (; node; node = node->next) cout << node->val << " ";
    cout << "\n";
}

int main() {
    ListNode d = {4, nullptr}, c = {3, &d}, b = {2, &c}, a = {1, &b};
    ListNode *previous = nullptr, *node = &a;
    for (int i = 0; i < 2; i++) {
        ListNode* rest = node->next;
        node->next = previous;
        previous = node;
        node = rest;
    }
    show(previous);
    show(node);
    show(&a);
    return 0;
}
