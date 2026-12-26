#include <algorithm>
#include <cstdlib>
using namespace std;

int depth(TreeNode* root) {
    if (root == nullptr) return 0;
    return 1 + max(depth(root->left), depth(root->right));
}

bool balanced(TreeNode* root) {
    if (root == nullptr) return true;
    return abs(depth(root->left) - depth(root->right)) <= 1;
}
