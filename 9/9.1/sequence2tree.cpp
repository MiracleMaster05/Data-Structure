#include <iostream>
#include <vector>
#include <string>
// #include <unordered_map>

using namespace std;

struct Node
{
    char val;
    Node *left, *right;
    explicit Node(char v) : val(v), left(nullptr), right(nullptr) {}
    // 用explicit防止隐式转换
};

// 把字符串转为 char 序列
vector<char> toVec(const string &s)
{
    vector<char> v;
    for (char c : s)
        if (!isspace((unsigned char)c))
            v.push_back(c);
    return v;
}

// 三种遍历验证
void preorder(Node *r, string &out) // 前序
{
    if (!r)
        return;
    out.push_back(r->val);
    preorder(r->left, out);
    preorder(r->right, out);
}
void inorder_(Node *r, string &out) // 中序
{
    if (!r)
        return;
    inorder_(r->left, out);
    out.push_back(r->val);
    inorder_(r->right, out);
}
void postorder(Node *r, string &out) // 后序
{
    if (!r)
        return;
    postorder(r->left, out);
    postorder(r->right, out);
    out.push_back(r->val);
}

void destroy(Node *r)
{
    if (!r)
        return;
    destroy(r->left);
    destroy(r->right);
    delete r;
}

// // 1) 前序 + 中序 构建

// 线性法查找 k
Node *buildPreInRec(const vector<char> &pre, int ps, int pe, // 前序区间 [ps..pe]
                    const vector<char> &in, int is, int ie) // 中序区间 [is..ie]
{
    if (ps > pe)
        return nullptr;

    char rootVal = pre[ps];
    Node *root = new Node(rootVal);

    // 线性搜索 root 在中序中的位置 k
    int k = -1;
    for (int i = is; i <= ie; ++i)
    {
        if (in[i] == rootVal)
        {
            k = i;
            break;
        }
    }
    if (k == -1)
    {
        // 这里可以抛异常/断言：输入不合法或有重复值
        cout << "Error: rootVal " << rootVal << " not found in inorder." << endl;
        return nullptr;
    }

    int leftSize = k - is; // 左子树大小

    // 左子树：前序 [ps+1 .. ps+leftSize]，中序 [is .. k-1]
    root->left = buildPreInRec(pre, ps + 1, ps + leftSize, in, is, k - 1);
    // 右子树：前序 [ps+leftSize+1 .. pe]，中序 [k+1 .. ie]
    root->right = buildPreInRec(pre, ps + leftSize + 1, pe, in, k + 1, ie);

    return root;
}

Node *buildFromPreIn(const vector<char> &pre, const vector<char> &in) // 前序 + 中序 构建
{
    if (pre.size() != in.size() || pre.empty())
        return nullptr;
    return buildPreInRec(pre, 0, (int)pre.size() - 1, in, 0, (int)in.size() - 1);
}
// 哈希表法查找 k
// Node *buildPreInRec(const vector<char> &pre, int ps, int pe,
//                     const vector<char> &in, int is, int ie,
//                     const unordered_map<char, int> &idx)
// {
//     if (ps > pe)
//         return nullptr;
//     char rootVal = pre[ps];
//     Node *root = new Node(rootVal);
//     int k = idx.at(rootVal);
//     int leftSize = k - is;

//     // TODO(1): 构建左子树
//     //  root->left = buildPreInRec( ...填入正确的 pre/in 区间... );
//     root->left = /* TODO(1) */ nullptr;

//     // TODO(2): 构建右子树
//     //  root->right = buildPreInRec( ...填入正确的 pre/in 区间... );
//     root->right = /* TODO(2) */ nullptr;

//     return root;
// }
// Node *buildFromPreIn(const vector<char> &pre, const vector<char> &in)
// {
//     if (pre.size() != in.size())
//         return nullptr;
//     unordered_map<char, int> idx;
//     for (int i = 0; i < (int)in.size(); ++i)
//         idx[in[i]] = i;
//     return buildPreInRec(pre, 0, (int)pre.size() - 1, in, 0, (int)in.size() - 1, idx);
// }

// 2) 中序 + 后序 构建
Node *buildInPostRec(const vector<char> &in, int is, int ie,
                     const vector<char> &post, int ps, int pe)
{
    if (ps > pe)
        return nullptr;
    char rootVal = post[pe];
    Node *root = new Node(rootVal);
    int k = -1;
    for (int i = is; i <= ie; ++i)
    {
        if (in[i] == rootVal)
        {
            k = i;
            break;
        }
    }
    if (k == -1)
    {
        // 这里可以抛异常/断言：输入不合法或有重复值
        cout << "Error: rootVal " << rootVal << " not found in inorder." << endl;
        return nullptr;
    }
    int leftSize = k - is;

    // 左子树：中序 [is .. k-1]，后序 [ps .. ps+leftSize-1]
    root->left = buildInPostRec(in, is, k - 1, post, ps, ps + leftSize - 1);
    // 右子树：中序 [k+1 .. ie]，后序
     root->right = buildInPostRec(in, k + 1, ie, post, ps + leftSize, pe - 1);

    return root;
}
Node *buildFromInPost(const vector<char> &in, const vector<char> &post)
{
    if (in.size() != post.size())
        return nullptr;
    return buildInPostRec(in, 0, (int)in.size() - 1, post, 0, (int)post.size() - 1);
}

// 打印三种遍历
void AllOrders(Node *r, const string &tag)
{
    string a, b, c;
    preorder(r, a);
    inorder_(r, b);
    postorder(r, c);
    cout << "[" << tag << "] "
         << "Pre=" << a << "  In=" << b << "  Post=" << c << "\n";
}

int main()
{
    // 一棵完美二叉树，A为根
    //          A
    //        /   \
    //       B     C
    //      / \   / \
    //     D  E  F   G
    string pre1 = "ABDECFG";
    string in1 = "DBEAFGC";
    string post1 = "DEBFGCA";

    auto Vpre = toVec(pre1);
    auto Vin = toVec(in1);
    auto Vpost = toVec(post1);

    // 用 前序+中序 构建
    Node *t1 = buildFromPreIn(Vpre, Vin);
    AllOrders(t1, "From Pre+In");

    // 用 中序+后序 构建
    Node *t2 = buildFromInPost(Vin, Vpost);
    AllOrders(t2, "From In+Post");

    // 前序+后序的一般不唯一
    string pre2 = "AB";
    string post2 = "BA";
    // 两棵不同的树，但 pre/post 相同
    Node *L = new Node('A');
    L->left = new Node('B'); // B 做左子
    Node *R = new Node('A');
    R->right = new Node('B'); // B 做右子
    AllOrders(L, "T_left");
    AllOrders(R, "T_right");

    destroy(t1);
    destroy(t2);
    destroy(L);
    destroy(R);
    return 0;
}