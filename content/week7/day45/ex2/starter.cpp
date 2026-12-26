ListNode* reverseList(ListNode* head) {
    ListNode* previous = nullptr;
    ListNode* node = head;
    while (node != nullptr) {
        node->next = previous;
        previous = node;
        node = node->next;
        if (node == previous) break;
    }
    return node;
}
