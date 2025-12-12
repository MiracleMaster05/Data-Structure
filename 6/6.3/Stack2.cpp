#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>
using namespace std;

template <class T>
class Stack {
public:
    virtual ~Stack() = default;               // 关键：虚析构
    virtual void clear() = 0;
    virtual bool push(const T& item) = 0;     // 入栈
    virtual bool pop(T& item) = 0;            // 出栈（弹出到 item）
    virtual bool isEmpty() const = 0;         // 判空
    virtual bool isFull() const = 0;          // 判满
};

template <class T>
class arrStack : public Stack<T> {
private:
    int mSize;    // 最大容量
    int top;      // 栈顶下标（-1为空）
    T*  st;       // 存储区

public:
    explicit arrStack(int size)
        : mSize(size), top(-1), st(nullptr) {
        if (mSize <= 0) throw std::invalid_argument("size must be > 0");
        st = new T[mSize];
    }

    // 默认容量
    arrStack() : mSize(100), top(-1), st(new T[mSize]) {}

    // 禁止浅拷贝
    arrStack(const arrStack&) = delete;
    arrStack& operator=(const arrStack&) = delete;

    ~arrStack() override {
        delete[] st;    // st 为 nullptr 也安全
    }

    void clear() override {
        top = -1;
    }

    bool push(const T& item) override {
        if (isFull()) return false;
        st[++top] = item;
        return true;
    }

    bool pop(T& item) override {
        if (isEmpty()) return false;
        item = st[top--];
        return true;
    }

    bool isEmpty() const override {
        return top < 0;
    }

    bool isFull() const override {
        return top + 1 >= mSize;
    }

    // 读栈顶
    bool top(T& item) const {
        if (isEmpty()) return false;
        item = st[top];
        return true;
    }

    // 当前元素个数
    int size() const { return top + 1; }
    // 容量
    int capacity() const { return mSize; }
};

// 返回操作序列；若不可达返回空 vector
vector<string> build_ops_for_target(int n, const vector<int>& target) {
    arrStack<int> st(n);
    vector<string> ops;
    int nextNum = 1;
    for (int x : target) {
        // 1) 将 x 压到栈顶（若可能）
        int topv;
        while ((!st.top(topv) || topv != x) && nextNum <= n) {
            st.push(nextNum);
            ops.push_back("push");
            ++nextNum;
        }

        // 2) 判断能否弹出得到 x
        if ( /* TODO:
                - 先判断栈非空：st.top(topv)
                - 再判断 topv == x
             */ ) {
            // TODO: pop 一次，记录 "pop"
            // int tmp; st.pop(tmp);
            // ops.push_back("pop");
        } else {
            return {}; // 无解
        }
    }
    return ops;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 5;
    vector<int> target{2,1,5,4,3}; // 示例：12345 → 21543

    auto ops = build_ops_for_target(n, target);

    if (ops.empty()) {
        cout << "无\n";
    } else {
        for (auto& s : ops) cout << s << "\n";
    }
    return 0;
}