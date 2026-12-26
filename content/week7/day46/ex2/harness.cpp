#include "list.h"
#include "solution.cpp"

// Input: the values, then the index the last node points back to (-1 for none).
int main() {
    ListNode* head = readList();
    int back = read<int>();
    ListNode *target = nullptr, *last = nullptr;
    int index = 0;
    for (ListNode* node = head; node; node = node->next, index++) {
        if (index == back) target = node;
        last = node;
    }
    if (last) last->next = target;
    print(hasCycle(head));
}
