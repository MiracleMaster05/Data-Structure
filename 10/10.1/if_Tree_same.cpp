/*判断两棵树是否相同*/
#include <iostream>
using namespace std;

// 孩子-兄弟表示
struct TreeNode {
    int val;               // 结点存放整型
    TreeNode* firstChild;  // 指向第一个孩子
    TreeNode* nextSibling; // 指向下一个兄弟

    TreeNode(int v)
        : val(v), firstChild(nullptr), nextSibling(nullptr) {}
};
// 判断两棵有序树是否相同
bool isSameTree(TreeNode* a, TreeNode* b) {
    if (a == nullptr && b == nullptr) {
        return true;
    }    
    if (a == nullptr && b!= nullptr 
        || b == nullptr && a!= nullptr){
        return false;
    }
    // 都非空树
    if (a->val != b->val) {
        return false;
    }
    // 比较孩子序列
    TreeNode* c1 = a->firstChild;
    TreeNode* c2 = b->firstChild;
    while (c1 != nullptr && c2 != nullptr) {
        // 递归比较对应子树
        if (!isSameTree(c1, c2)) {
            return false;
        }
        // 同时往下一个兄弟移动
        c1 = c1->nextSibling;
        c2 = c2->nextSibling;
    }

    // 跳出循环时，至少有一个已经到链尾
    if (c1 == nullptr && c2 != nullptr 
        || c1 != nullptr && c2 == nullptr) {
        return false;
    }
    return true;
}
void judge(TreeNode* t1, TreeNode* t2){
    if (isSameTree(t1, t2)) {
        cout << "Two tree are same.\n";
    } else {
        cout << "Two tree are different.\n";
    }
}
// 测试
int main() {
    TreeNode* t1 = new TreeNode(1);
    t1->firstChild = new TreeNode(2);
    t1->firstChild->nextSibling = new TreeNode(3);
    

    TreeNode* t2 = new TreeNode(1);
    t2->firstChild = new TreeNode(2);
    t2->firstChild->nextSibling = new TreeNode(3);

    judge(t1, t2);

    cout << "Add a child to t1.Then judge again. \n";
    t1->firstChild->firstChild= new TreeNode(4);

    judge(t1, t2);

    // 释放内存
    delete t1;
    delete t2;
    return 0;
}