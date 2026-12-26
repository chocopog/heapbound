#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
};

int main() {
    ListNode e = {5, nullptr}, d = {4, &e}, c = {3, &d}, b = {2, &c}, a = {1, &b};
    ListNode *slow = &a, *fast = &a;
    while (fast && fast->next) {
        cout << slow->val << fast->val << " ";
        slow = slow->next;
        fast = fast->next->next;
    }
    cout << "\n" << slow->val << "\n";
    e.next = &c;
    cout << e.next->next->val << "\n";
    return 0;
}
