#include "list.h"
#include "solution.cpp"

int main() {
    ListNode* head = readList();
    auto k = read<int>();
    printList(removeFromEnd(head, k));
}
