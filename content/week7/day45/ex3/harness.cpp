#include "list.h"
#include "solution.cpp"

int main() {
    ListNode* head = readList();
    auto x = read<int>();
    printList(removeAll(head, x));
}
