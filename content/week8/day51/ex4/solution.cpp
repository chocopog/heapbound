bool mirror(TreeNode* a, TreeNode* b) {
    if (a == nullptr || b == nullptr) return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}

bool symmetric(TreeNode* root) {
    return root == nullptr || mirror(root->left, root->right);
}
