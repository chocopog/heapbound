#include "tree.h"
#include "solution.cpp"

int main() {
    TreeNode* root = readTree();
    printTree(mirrorTree(root));
}
