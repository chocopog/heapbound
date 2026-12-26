ListNode* reverseList(ListNode* head) {
    ListNode* previous = nullptr;
    ListNode* node = head;
    while (node != nullptr) {
        ListNode* rest = node->next;
        node->next = previous;
        previous = node;
        node = rest;
    }
    return previous;
}
