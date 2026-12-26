#include "list.h"
#include "solution.cpp"

int main() {
    ListNode* a = readList();
    ListNode* b = readList();
    print(sameList(a, b));
}
