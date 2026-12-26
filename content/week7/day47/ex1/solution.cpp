#include <iostream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

void before(TreeNode* t) {
    if (!t) return;
    cout << t->val << " ";
    before(t->left);
    before(t->right);
}

void between(TreeNode* t) {
    if (!t) return;
    between(t->left);
    cout << t->val << " ";
    between(t->right);
}

int main() {
    TreeNode d = {4, nullptr, nullptr}, b = {2, &d, nullptr}, c = {3, nullptr, nullptr};
    TreeNode a = {1, &b, &c};
    before(&a);
    cout << "\n";
    between(&a);
    cout << "\n";
    return 0;
}
