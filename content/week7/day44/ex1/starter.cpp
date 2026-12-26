#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
};

void show(ListNode* node) {
    while (node) {
        cout << node->val << " ";
        node = node->next;
    }
    cout << "\n";
}

int main() {
    ListNode a = {1, nullptr}, b = {2, &a}, c = {3, &b};
    show(&c);
    c.next = &a;
    show(&c);
    cout << c.next->val + b.next->val << "\n";
    return 0;
}
