ListNode* removeFromEnd(ListNode* head, int k) {
    ListNode dummy(0, head);
    ListNode* front = &dummy;
    ListNode* back = &dummy;
    for (int i = 0; i <= k; i++) front = front->next;
    while (front != nullptr) {
        front = front->next;
        back = back->next;
    }
    back->next = back->next->next;
    return dummy.next;
}
