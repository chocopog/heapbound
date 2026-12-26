// Linked lists for exercises. In the input, a list is one line: "1 2 3".
#pragma once
#include "harness.h"

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* n = nullptr) : val(v), next(n) {}
};

// These exercises are about pointers, not cleanup, so leaks are not reported.
extern "C" int __lsan_is_turned_off() { return 1; }

inline ListNode* readList() {
    ListNode start;
    ListNode* tail = &start;
    for (int value : read<std::vector<int>>()) {
        tail->next = new ListNode(value);
        tail = tail->next;
    }
    return start.next;
}

inline void printList(const ListNode* node) {
    int count = 0;
    for (; node; node = node->next) {
        if (++count > 1000) {
            std::cout << " ... (the list never ends)";
            break;
        }
        std::cout << (count > 1 ? " " : "") << node->val;
    }
    std::cout << "\n";
}
