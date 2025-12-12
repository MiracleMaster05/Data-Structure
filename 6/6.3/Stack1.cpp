// #include <bits/stdc++.h>
#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>

using namespace std;

template <class T>
class SeqStack {
public:
    explicit SeqStack(size_t cap) : cap_(cap), top_(-1), buf_(std::make_unique<T[]>(cap)) {}
    bool empty() const { return top_ < 0; }
    bool full()  const { return static_cast<size_t>(top_ + 1) == cap_; }
    size_t size() const { return static_cast<size_t>(top_ + 1); }
    bool push(const T& x) { if (full()) return false; buf_[++top_] = x; return true; }
    bool pop() { if (empty()) return false; --top_; return true; }
    const T& top() const { if (empty()) throw runtime_error("stack underflow"); return buf_[top_]; }
private:
    size_t cap_;
    int top_;
    unique_ptr<T[]> buf_;
};

// 返回操作序列（例如 {"push","push","pop",...}）；若不可达返回空 vector
vector<string> build_ops_for_target(int n, const vector<int>& target) {
    SeqStack<int> st(n);
    vector<string> ops;

    int next_in = 1; // 下一个可入栈的数（来自 1..n）

    for (int x : target) {
        // 1) 将 x 压到栈顶（若可能）
        while ( st.empty() || st.top() != x && next_in <= n ) {
            // TODO: 把 next_in 入栈，记录 "push"
            // st.push(next_in);
            // ops.push_back("push");
            // ++next_in;
        }

        // 2) 此时要么栈顶是 x，要么无解
        if ( /* TODO: 判断能否弹出得到 x（提示：先判空，再看 st.top() 是否等于 x） */ ) {
            // TODO: 执行 pop，记录 "pop"
            // st.pop();
            // ops.push_back("pop");
        } else {
            return {}; // 无解
        }
    }
    return ops; // 可行
}

int main() {
    // 示例：输入 1..5，目标 2 1 5 4 3
    int n = 5;
    vector<int> target{2,1,5,4,3};

    auto ops = build_ops_for_target(n, target);

    if (ops.empty()) {
        cout << "无\n";
    } else {
        // 打印一条可行的操作序列
        for (auto& s : ops) cout << s << "\n";
    }
    return 0;
}
