#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

vector<int> largestPerRow(TreeNode* root) {
    vector<int> result;
    queue<TreeNode*> q;
    if (root != nullptr) q.push(root);
    while (!q.empty()) {
        int size = q.size();
        int best = q.front()->val;
        for (int i = 0; i < size; i++) {
            TreeNode* node = q.front();
            q.pop();
            best = max(best, node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        result.push_back(best);
    }
    return result;
}
