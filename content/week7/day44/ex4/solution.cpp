int binaryValue(ListNode* head) {
    int result = 0;
    for (ListNode* node = head; node != nullptr; node = node->next) {
        result = result * 2 + node->val;
    }
    return result;
}
