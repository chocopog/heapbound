int positionOf(ListNode* head, int x) {
    int position = 0;
    for (ListNode* node = head; node != nullptr; node = node->next) {
        if (node->val == x) return position;
        position++;
    }
    return -1;
}
