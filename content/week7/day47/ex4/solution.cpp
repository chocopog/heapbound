bool hasPath(TreeNode* root, int target) {
    if (root == nullptr) return false;
    if (root->left == nullptr && root->right == nullptr) return root->val == target;
    int rest = target - root->val;
    return hasPath(root->left, rest) || hasPath(root->right, rest);
}
