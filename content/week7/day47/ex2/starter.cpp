int leaves(TreeNode* root) {
    if (root->left == nullptr && root->right == nullptr) return 1;
    return 1 + leaves(root->left) + leaves(root->right);
}
