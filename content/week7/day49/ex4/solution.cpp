bool sameTree(TreeNode* a, TreeNode* b) {
    if (a == nullptr && b == nullptr) return true;
    if (a == nullptr || b == nullptr) return false;
    return a->val == b->val && sameTree(a->left, b->left) && sameTree(a->right, b->right);
}
