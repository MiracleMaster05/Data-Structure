#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 二叉树结点
struct Node {
    char data;
    Node *left;
    Node *right;

    Node(char x) : data(x), left(nullptr), right(nullptr) {}
};

// 根据扩充二叉树的前序序列构建二叉树
// 约定用 '#' 表示空结点
vector<char> toVec(const string &s)
{
    vector<char> v;
    for (char c : s)
        if (!isspace((unsigned char)c)) // 强制转换
            v.push_back(c); // 过滤空白字符
    return v;
}
Node* buildFromPreorder(const vector<char> &in, int &ps) {
    Node *root = nullptr;
    char ch = in[ps++];
    if (ch == '#') {
        return nullptr;
    }
    root = new Node(ch);
    root->left = buildFromPreorder(in, ps);
    root->right = buildFromPreorder(in, ps);
    return root;
}

// 先序遍历
void preorder(Node *root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << ' ';
    preorder(root->left);
    preorder(root->right);
}

// 后序释放整棵树
void destroyTree(Node *root) {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    // 空结点用 # 表示，结点之间用空格分隔
    const string str = "a b d h # # # e # # c f # # g # #";
    cout << "Building tree from preorder: \n" << str << endl;
    int index=0;
    Node *root = buildFromPreorder(toVec(str), index);
    //如果要用输入流，需要在函数中改成传入流对象istream &in

    // 测试：输出先序遍历结果（只输出非 '#' 的结点）
    // 看是否和原始二叉树的先序一致
    cout << "Real Preorder: "<<endl;
    preorder(root);
    cout << endl;

    destroyTree(root);

    return 0;
}
