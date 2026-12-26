#include "tree.h"
#include "solution.cpp"

int main() {
    TreeNode* root = readTree();
    auto target = read<int>();
    print(closestInTree(root, target));
}
