int largest(ListNode* head) {
    int best = head->val;
    ListNode* node = head;
    while (node != nullptr) {
        if (node->val > best) best = node->val;
        node = node->next;
    }
    return best;
}
