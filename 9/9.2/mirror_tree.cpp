#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Node{
    char val;
    Node* left;
    Node* right;
    Node(char x) : val(x), left(nullptr), right(nullptr) {}
};
vector<char> toVec(const string &s)
{   
     vector<char> v;
    for (char c : s)
        if (!isspace((unsigned char)c)) // 强制转换
            v.push_back(c); // 过滤空白字符
    return v;
}

Node* BuildPreorder(const vector<char> &in, int &ps) {
    Node *root = nullptr;
    char ch = in[ps++];
    if (ch == '#') {
        return nullptr;
    }
    root = new Node(ch);
    root->left = BuildPreorder(in, ps);
    root->right = BuildPreorder(in, ps);
    return root;
}
// 递归实现镜像树，后序
Node* mirrorTree(Node* &root) {
    // 基础情况：如果节点为空，直接返回
    if (root == nullptr) {
        return nullptr;
    }
    
    // 递归处理左子树和右子树
    mirrorTree(root->left);
    mirrorTree(root->right);
    
    // 交换当前节点的左右子树
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
    
    // 返回修改后的根节点
    return root;
}
void PrintTree(Node* root){
     if (root == nullptr) {
        return;
    }
    cout << root->val << ' ' ;
    PrintTree(root->left);
    PrintTree(root->right);

}
int main(){
    string in = "A B D # # # C E # G # # F H # # I # #";
    cout << "含#号初始序列：\n" << in << endl;
    vector<char> inorder = toVec(in);
    int ps = 0;
    Node* root = BuildPreorder(inorder, ps);
    cout << "初始树：（前序）" << endl;
    PrintTree(root);
    cout << endl;
    cout << "镜像树：（前序）" << endl;
    mirrorTree(root);
    PrintTree(root);
    return 0;
}