int largest(ListNode* head) {
    int best = 0;
    ListNode* node = head;
    while (node->next != nullptr) {
        if (node->val > best) best = node->val;
        node = node->next;
    }
    return best;
}
