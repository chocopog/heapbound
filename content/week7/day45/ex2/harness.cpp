#include "list.h"
#include "solution.cpp"

int main() {
    ListNode* head = readList();
    printList(reverseList(head));
}
