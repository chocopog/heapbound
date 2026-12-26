#include "tree.h"
#include "solution.cpp"

int main() {
    TreeNode* root = readTree();
    print(largestPerRow(root));
}
