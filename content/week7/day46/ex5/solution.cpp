ListNode* reverseList(ListNode* node) {
    ListNode* previous = nullptr;
    while (node != nullptr) {
        ListNode* rest = node->next;
        node->next = previous;
        previous = node;
        node = rest;
    }
    return previous;
}

bool mirrorList(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode* back = reverseList(slow);
    while (back != nullptr) {
        if (head->val != back->val) return false;
        head = head->next;
        back = back->next;
    }
    return true;
}
