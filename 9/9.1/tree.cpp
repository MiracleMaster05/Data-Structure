#include <iostream>
using namespace std;

// 二叉树节点定义
struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

// 二叉树类定义
class BinaryTree {
private:
    TreeNode* root;

    // 递归函数：计算叶结点个数
    int countLeaves(TreeNode* node) {
        // 递归实现
        if (node == nullptr) {
            return 0;
        }
        if (node->left == nullptr && node->right == nullptr) {
            return 1;
        }
        return countLeaves(node->left) + countLeaves(node->right);
    }

    // 递归函数：计算二叉树高度
    int height(TreeNode* node) {
        // 递归实现
        if (node == nullptr) {
            return 0;
        }
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);
        return max(leftHeight, rightHeight) + 1;
    }

public:
    BinaryTree() : root(nullptr) {}

    TreeNode* getRoot() { return root; }
    void setRoot(TreeNode* r) { root = r; }

    int getLeafCount() {
        return countLeaves(root);
    }

    int getHeight() {
        return height(root);
    }
};

// 测试样例
int main() {
    BinaryTree tree;
    TreeNode* A = new TreeNode(1);
    TreeNode* B = new TreeNode(2);
    TreeNode* C = new TreeNode(3);
    A->left = B;
    A->right = C;
    tree.setRoot(A);

    cout << "叶结点个数: " << tree.getLeafCount() << endl;
    cout << "二叉树高度: " << tree.getHeight() << endl;

    return 0;
}
