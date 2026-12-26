int positionOf(ListNode* head, int x) {
    int position = 0;
    for (ListNode* node = head; node != nullptr; node = node->next) {
        // TODO: found it? Otherwise count on
        (void)x, (void)position;  // delete this line
    }
    return -1;
}
