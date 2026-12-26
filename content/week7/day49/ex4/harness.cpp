#include "tree.h"
#include "solution.cpp"

int main() {
    TreeNode* a = readTree();
    TreeNode* b = readTree();
    print(sameTree(a, b));
}
