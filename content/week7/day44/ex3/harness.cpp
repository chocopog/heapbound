#include "list.h"
#include "solution.cpp"

int main() {
    ListNode* head = readList();
    auto x = read<int>();
    print(positionOf(head, x));
}
