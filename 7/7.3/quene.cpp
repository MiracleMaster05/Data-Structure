#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

// 队列抽象模板
template <class T>
class Queue {
public: 
    virtual ~Queue() = default;
    virtual void clear() = 0;                     // 变为空队列
    virtual bool enQueue(const T item) = 0;       // 入队
    virtual bool deQueue(T& item) = 0;            // 出队并返回队头
    virtual bool getFront(T& item) = 0;           // 返回队头但不删除
    virtual bool isEmpty() = 0;                   // 判空
    virtual bool isFull() = 0;                    // 判满
};

// 环形顺序队列
template <class T>
class arrQueue : public Queue<T> {
private:
    int mSize;   // 容量
    int front;   // 指向队头元素位置
    int rear;    // 指向下一个可插入位置
    int count;   // 当前元素个数
    T*  data;
public:
    explicit arrQueue(int cap = 1024)
        : mSize(cap), front(0), rear(0), count(0), data(new T[cap]) {}
    ~arrQueue() override { delete[] data; }  // 析构函数

    void clear() override {
        front = rear = count = 0;
    }

    bool enQueue(const T item) override { // 入队
        if (isFull()) return false;
        data[rear] = item;
        rear = (rear + 1) % mSize;
        ++count; 
        return true;
    }

    bool deQueue(T& item) override {  // 出队
        if (isEmpty()) return false;
        item = data[front];
        front = (front + 1) % mSize;
        --count;
        return true;
    }

    bool getFront(T& item) override {  // 返回队头
        if (isEmpty()) return false;
        item = data[front];
        return true;
    }

    bool isEmpty() override {
        return count == 0;
    }

    bool isFull() override {
        return count == mSize;
    }

    int getnum() {  // 返回当前元素个数
        return count;
    }
};

// 舞伴配对：算法框架
struct Pair {
    string man;
    string woman;
};

/// 单轮配对：从男、女队各取一个进行配对；多余者保留到下一轮
template <class Q>
vector<Pair> matchOneRound(Q& men, Q& women, int max_pairs = INT_MAX) {
    vector<Pair> pairs;
    while (!men.isEmpty() && !women.isEmpty() && (int)pairs.size() < max_pairs) {
        string m, w;
        men.deQueue(m);
        women.deQueue(w);
        pairs.push_back({m, w});
    }
    return pairs;
}

/// 多轮配对模拟：每轮打印配对结果，剩余者进入下一轮
template <class Q>
void simulateDance(Q& men, Q& women, int rounds = 1) {
    for (int r = 1; r <= rounds; ++r) {
        cout << "第 " << r << " 轮配对\n";
        auto pairs = matchOneRound(men, women);
        if (pairs.empty()) {
            cout << "本轮无配对产生：至少一条队列为空。\n";
        } else {
            for (size_t i = 0; i < pairs.size(); ++i) {
                cout << "Pair " << (i + 1) << ": " 
                     << pairs[i].man << " -- " << pairs[i].woman << "\n";
            }
        }

        // 输出等待者情况
        if (!men.isEmpty() || !women.isEmpty()) {
            cout << "等待进入下一轮的未配对：\n";
            if (!men.isEmpty()) cout << "  男队还剩 " << men.getnum() << " 人\n";
            else if (!women.isEmpty()) cout << "  女队还剩 " << women.getnum() << " 人\n";
        } else {
            cout << "两队均已清空。\n";
        }
        cout << "\n";
    }
}

// 演示主程序

int main() {
    // 1) 准备两条队列
    arrQueue<string> men(100), women(100);

    // 2) 初始化数据，手动设置
    men.enQueue("A"); men.enQueue("B"); men.enQueue("C");
    women.enQueue("D"); women.enQueue("E");

    // cout << "第一行：n m（男性/女性人数）\n" << "第二行：n 个男士姓名\n"
    //      << "第三行：m 个女士姓名"<< endl;
    /*
    int n, m; 
    if (cin >> n >> m) {
        for (int i = 0; i < n; ++i) { string name; cin >> name; men.enQueue(name); }
        for (int j = 0; j < m; ++j) { string name; cin >> name; women.enQueue(name); }
    }
    */

    simulateDance(men, women);

    return 0;
}
