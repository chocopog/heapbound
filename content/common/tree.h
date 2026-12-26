// Binary trees for exercises. In the input, a tree is one line, level by level,
// with # for a missing child: "3 9 20 # # 15 7".
#pragma once
#include <queue>
#include "harness.h"

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v = 0, TreeNode* l = nullptr, TreeNode* r = nullptr) : val(v), left(l), right(r) {}
};

extern "C" int __lsan_is_turned_off() { return 1; }

inline TreeNode* readTree() {
    std::vector<std::string> words = read<std::vector<std::string>>();
    if (words.empty() || words[0] == "#") return nullptr;
    TreeNode* root = new TreeNode(std::stoi(words[0]));
    std::queue<TreeNode*> waiting;
    waiting.push(root);
    std::size_t next = 1;
    while (!waiting.empty() && next < words.size()) {
        TreeNode* node = waiting.front();
        waiting.pop();
        for (TreeNode** child : {&node->left, &node->right}) {
            if (next < words.size() && words[next] != "#") {
                *child = new TreeNode(std::stoi(words[next]));
                waiting.push(*child);
            }
            next++;
        }
    }
    return root;
}

inline void printTree(const TreeNode* root) {
    std::vector<std::string> words;
    std::queue<const TreeNode*> waiting;
    waiting.push(root);
    while (!waiting.empty()) {
        const TreeNode* node = waiting.front();
        waiting.pop();
        words.push_back(node ? std::to_string(node->val) : "#");
        if (node) {
            waiting.push(node->left);
            waiting.push(node->right);
        }
    }
    while (!words.empty() && words.back() == "#") words.pop_back();
    print(words);
}
