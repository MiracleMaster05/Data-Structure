#include <iostream>

struct Node {
    int data{};
    Node* next{nullptr};
};

struct SigleList {
    Node* head{nullptr}; // 头结点指针
    SigleList() {
        head = new Node(); // 构造空的head
    }

    ~SigleList() {
        Node* p = head;
        while (p) {
            Node* temp = p->next;
            delete p;
            p = temp;
        }
    }

    // 在尾部追加单个结点
    void append(int x) {
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = new Node{ x, nullptr };
    }

    // 查找：n==-1 返回头结点；n==0 返回第一个有效结点；n>=0 返回第 n 个有效结点
    Node* setPos(int n) const {
        if (n == -1) return head;

        if (n < -1) return nullptr; // 非法情况
        int count = 0;
        Node* p = head->next;       // 第一个有效结点
        while (p != nullptr && count < n) {
            p = p->next;
            ++count;
        }
        // 若结点数 < n+1，则 p 会为 nullptr
        return p;
    }
};

int main() {
    SigleList list;
    list.append(10);
    list.append(20);
    list.append(30);
    list.append(40);
    
    // 演示：-1 返回头结点
    int m = -1;

    Node* h = list.setPos(m);
    std::cout << "setPos(" << m << "): head (Address)= " << h << "\n";
    std::cout << "setPos(" << m << "): head= " << h->data << "\n";

    // 0 -> 第1个有效结点
    if (Node* p0 = list.setPos(0)) std::cout << "setPos(0): " << p0->data << "\n";
    if (Node* p1 = list.setPos(1)) std::cout << "setPos(1): " << p1->data << "\n";
    if (Node* p2 = list.setPos(2)) std::cout << "setPos(2): " << p2->data << "\n";
    if (Node* p3 = list.setPos(3)) std::cout << "setPos(3): " << p3->data << "\n";
    // 越界：返回 nullptr
    if (Node* px = list.setPos(5)) std::cout << "setPos(5): " << px->data << "\n";
    else std::cout << "setPos(5): " << "nullptr" << "\n";
}
