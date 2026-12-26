ListNode* removeAll(ListNode* head, int x) {
    ListNode dummy(0, head);
    ListNode* node = &dummy;
    while (node->next != nullptr) {
        // TODO: skip node->next if it holds x, otherwise move on
        (void)x;            // delete this line
        node = node->next;
    }
    return dummy.next;
}
