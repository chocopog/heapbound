ListNode* removeAll(ListNode* head, int x) {
    ListNode dummy(0, head);
    ListNode* node = &dummy;
    while (node->next != nullptr) {
        if (node->next->val == x) node->next = node->next->next;
        else node = node->next;
    }
    return dummy.next;
}
