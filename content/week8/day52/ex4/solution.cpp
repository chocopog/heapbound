#include <cstdlib>
using namespace std;

int closestInTree(TreeNode* root, int target) {
    int best = root->val;
    while (root != nullptr) {
        int now = abs(root->val - target), old = abs(best - target);
        if (now < old || (now == old && root->val < best)) best = root->val;
        root = target < root->val ? root->left : root->right;
    }
    return best;
}
