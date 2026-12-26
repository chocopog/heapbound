int fromEnd(ListNode* head, int k) {
    ListNode* front = head;
    ListNode* back = head;
    for (int i = 0; i < k; i++) front = front->next;
    while (front != nullptr) {
        front = front->next;
        back = back->next;
    }
    return back->val;
}
