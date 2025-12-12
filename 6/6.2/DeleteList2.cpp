#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data{};
    Node* next{nullptr};
};

struct SingleList {
    Node* head{nullptr}; // 无头结点：head 指向第一个有效结点

    // --- 析构：释放整条链表（来自参考代码思路） ---
    ~SingleList() {
        Node* p = head;
        while (p) {
            Node* temp = p->next;
            delete p;
            p = temp;
        }
        head = nullptr; // 习惯性置空，便于调试观察
    }

    // 表头插入单个结点
    void push_front(int x) {
        Node* n = new Node{ x, head };
        head = n;
    }

    // 在尾部追加单个结点
    void append(int x) {
        if (!head) { head = new Node{x, nullptr}; return; }
        Node* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = new Node{x, nullptr};
    }

    // 一次性依次输出整条链表
    void printList(const string& tag = "") const {
        if (!tag.empty()) cout << "[" << tag << "]\n";
        cout << "head = " << head << "\n";
        const Node* p = head;
        cout << "list: ";
        if (!p) cout << "<empty>";
        while (p) {
            cout << p->data;
            p = p->next;
            if (p) cout << " -> ";
        }
        cout <<  endl;
    }

    // 删除所有等于 key 的结点，返回删除个数。
    int erase_1(int key) {
        int removed = 0;
        // 先处理可能连续出现在表头的 key
        while (head && head->data == key) {
            Node* del = head;
            head = head->next;
            delete del;
            ++removed;
        }
        // 现在 head 为 nullptr 或 head->data != key
        Node* prev = head;
        if (!prev) return removed; // 链表已空
        Node* curr = head->next;
        while (curr) {
            if (curr->data == key) {
                prev->next = curr->next; // 跨过 curr
                delete curr;
                curr = prev->next;
                ++removed;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
        return removed;
    }

    // 使用“指向指针”的游标，统一处理 head 和中间结点，逻辑更紧凑。
    int erase_2(int key) {
        int removed = 0;
        Node** cur = &head; // 二级指针游标，始终指向“下一跳指针”的位置
        while (*cur) {
            if ((*cur)->data == key) {
                Node* del = *cur;      // 当前要删除的结点
                *cur = (*cur)->next;   // 指针跨过 del
                delete del;
                ++removed;
            } else {
                cur = &((*cur)->next); // 沿着 next 的地址继续前进
            }
        }
        return removed;
    }
};

int main() {
    SingleList lst;

    lst.append(20);
    lst.append(10);
    lst.append(20);
    lst.push_front(5);
    lst.append(30);     
 
    lst.printList("init");

    int removed1 = lst.erase_1(20);
    cout << "erase_1 removed = " << removed1 << "\n";
    lst.printList("after v1 (delete 20)"); // 期望: 5 -> 10 -> 30

    // 再插入一些 20，测试方法二
    lst.push_front(20);  // 20 -> 5 -> 10 -> 30
    lst.append(20);      // 20 -> 5 -> 10 -> 30 -> 20
    lst.printList("before v2");

    int removed2 = lst.erase_2(20);
    cout << "erase_2 removed = " << removed2 << "\n";
    lst.printList("after v2 (delete 20)"); // 期望: 5 -> 10 -> 30

    // ====== 删除到空，观察 head 的变化 ======
    cout << "\ndelete all to empty...\n";
    lst.erase_2(5);
    lst.erase_2(10);
    lst.erase_2(30);
    lst.printList(); // 期望 head = nullptr, list: <empty>

    return 0;
}
