ListNode* oddFirst(ListNode* head) {
    ListNode oddDummy, evenDummy;
    ListNode *oddTail = &oddDummy, *evenTail = &evenDummy;
    bool odd = true;
    for (ListNode* node = head; node != nullptr; node = node->next) {
        if (odd) {
            oddTail->next = node;
            oddTail = node;
        } else {
            evenTail->next = node;
            evenTail = node;
        }
        odd = !odd;
    }
    evenTail->next = nullptr;
    oddTail->next = evenDummy.next;
    return oddDummy.next;
}
