#include <utility>
using namespace std;

TreeNode* mirrorTree(TreeNode* root) {
    if (root == nullptr) return nullptr;
    mirrorTree(root->left);
    mirrorTree(root->right);
    // TODO: something is missing here
    return root;
}
