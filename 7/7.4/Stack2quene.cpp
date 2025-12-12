#include <stack>
#include <stdexcept>
#include <iostream>
using namespace std;

// 用两个栈实现队列
template <class T>
class TwoStackQueue {
private:
    std::stack<T> in_;   // 入队
    std::stack<T> out_;  // 出队/取队头

    // 将 in_ 的元素搬到 out_，只在 out_ 为空时搬一次（关键：保持均摊 O(1)）
    void shift_() {
        if (out_.empty())
        {
            while (!in_.empty())
            {
                out_.push(in_.top()); in_.pop(); // 将 in_ 栈顶元素弹出并压入 out_
            }
        }
    }
public:
    TwoStackQueue() = default;

    void clear() {
        // 清空栈
        while (!in_.empty())  in_.pop();
        while (!out_.empty()) out_.pop();
    }

    bool isEmpty() const {
        // 判空
        return in_.empty() && out_.empty();
    }

    std::size_t size() const {
        // 元素个数
        return in_.size() + out_.size();
    }

    void enQueue(const T& x) {
        in_.push(x); // 入队
    }

    T deQueue() {
        // 出队
        shift_();
        if (out_.empty())
            throw std::out_of_range("empty queue.");
        T item = out_.top();
        out_.pop();
        return item;
    }

    const T& front() {
        // 取队头
        // 提示：同上先 shift_()；若 out_ 为空抛异常；否则返回 out_.top() 的引用。
        shift_();
        if (out_.empty())
            throw std::out_of_range("empty queue.");
        else return out_.top();
    }
};

int main() {
    TwoStackQueue<int> q;
    q.enQueue(1); q.enQueue(2); q.enQueue(3);
    cout << "队列元素：1 2 3 " << endl;
    cout << "队首元素：" << q.front() << "\n";   // 期望：1
    cout << "出队验证：";
    cout << q.deQueue() << " ";     // 期望：1
    cout << q.deQueue() << " " << endl;  // 期望：2
    q.enQueue(4); q.enQueue(5);
    cout << "入队：4 5 " << endl;
    cout << "出队验证：";
    while (!q.isEmpty()) {cout << q.deQueue() << " ";} // 期望：3 4 5
    return 0;
}
