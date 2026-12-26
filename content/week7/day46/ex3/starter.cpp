int fromEnd(ListNode* head, int k) {
    ListNode* front = head;
    ListNode* back = head;
    // TODO: give front its head start
    (void)k;  // delete this line
    while (front != nullptr) {
        front = front->next;
        if (front != nullptr) back = back->next;  // TODO: is this "if" still right?
    }
    return back->val;
}
