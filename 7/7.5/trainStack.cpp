#include <iostream>
#include <vector>
#include <stack>

using namespace std;


struct Op {
    char type;  // I = 进站(push), O = 出站(pop)
    int car;    // 车厢编号
};
/// @brief 基于栈模拟的火车调度
/// @param n      车厢总数（到站序列为 1..n）
/// @param target 目标出站序列（长度应为 n, 为 1..n 的某排列）
/// @param cap    栈容量上限（默认无上限）
/// @param plan   输出的调度操作序列（I/O）
/// @return       是否可实现该出站序列
bool scheduleByStack(int n, const vector<int>& target,
                     int cap, vector<Op>& plan) {
    plan.clear();
    stack<int> st;

    int out = 0; // 指向 target[out]：下一节要发的车厢
    for (int in = 1; in <= n; ++in) {
        // 编号为 in 的车厢进站
        // 容量判断（若有上限）
        if ((int)st.size() == cap) {
            cout << "cannot push." << in << "\n";
            // 站台已满，无法再进
            return false;
        }

        // 进站
        st.push(in);
        plan.push_back({'I', in});

        // 能出就出
        while (out < n && !st.empty() && st.top() == target[out]) {
            int x = st.top(); st.pop();
            plan.push_back({'O', x});
            ++out;
        }
    }

    // 所有车厢都已进站后，再把能出的都出完
    while (out < n && !st.empty() && st.top() == target[out]) {
        // TODO: 出站（pop），记录操作，并推进 out
        int x = st.top(); st.pop();
        plan.push_back({'O', x});
        ++out;
    }
    return out == n;
}

int main() {
    int n;
    cout << "Input number of cars: ";
    cin >> n;
    cout << "Original car sequence: ";
    for(int i = 0; i < n; ++i) {
        cout << i+1 << " ";
    }
    cout << "\n";
    vector<int> target(n);
    cout << "Input target sequence: ";
    for (int i = 0; i < n; ++i) cin >> target[i];

    vector<Op> plan;
    bool ok = scheduleByStack(n, target, n+1, plan);

    if (!ok) {
        cout << "Cannot schedule by stack.\n";  // 该出站序列不可由栈实现
    } else {
        cout << "Can be scheduled by stack.\n";
        // 输出调度方案
        for (auto &op : plan) {
            if (op.type == 'I') {
                cout << "push " << op.car << "\n";
            } else {
                cout << "pop  " << op.car << "\n";
            }
        }
    }
    return 0;
}
