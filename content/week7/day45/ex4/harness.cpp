#include "list.h"
#include "solution.cpp"

int main() {
    ListNode* a = readList();
    ListNode* b = readList();
    printList(mergeLists(a, b));
}
