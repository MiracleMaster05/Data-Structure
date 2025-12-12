#include <iostream>

struct Node {
    int data{};
    Node* next{nullptr};
};

struct SingleList {
    Node* head{nullptr}; // 无头结点：head 指向第一个有效结点

    ~SingleList() {
        Node* p = head;
        while (p) {
            Node* temp = p->next;
            delete p;
            p = temp;
        }
    }

    // 表头插入单个结点
    void push_front(int x) {
        Node* n = new Node{ x, head };
        head = n;
    }

    // 在尾部追加单个结点
    void append(int x) {
        if (!head) { head = new Node{x, nullptr}; return; } // head 为空
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = new Node{x, nullptr};
    }

    // 递归辅助函数：在以 p 为首结点的链表中，返回第 i 个结点（不用头结点）
        static Node* recurs(Node* p, int i) {
        if (i <= 0 || p == nullptr) return nullptr;   // 非法或越界
        if (i == 1) return p;                         // 命中
        return recurs(p->next, i - 1);                   // 递归下个结点，i-1
    }

    Node* setPos(int i) const {
        return recurs(head, i);
    }
};

int main() {
    SingleList lst;

    // 构造：尾部插入
    lst.append(10);
    lst.append(20);
    lst.append(30);
    lst.push_front(5);

    int m = 5;
    // 连续查找
    if (Node* p1 = lst.setPos(1)) std::cout << "i=1 (Address): " << p1 << "\n";
    if (Node* p1 = lst.setPos(1)) std::cout << "i=1: " << p1->data << "\n";
    if (Node* p2 = lst.setPos(2)) std::cout << "i=2: " << p2->data << "\n"; 
    if (Node* p3 = lst.setPos(3)) std::cout << "i=3: " << p3->data << "\n"; 

    // 一次性查找，含越界检查
    if (Node* px = lst.setPos(m)) std::cout << "i=" << m << ": " << px->data << "\n";
    else std::cout << "i=" << m << ": nullptr\n";
}
