#include <iostream>
using namespace std;

// 定义Edge结构体
struct Edge {
    int from;   // 边的起点
    int to;     // 边的终点
    int weight; // 边的权重
    Edge(int f = -1, int t = -1, int w = 1) : from(f), to(t), weight(w) {}
};

// 定义邻接表中的节点结构体
struct listUnit {
    int vertex; // 顶点编号
    int weight; // 边的权重
};

// 链表节点模板类
template <class Elem>
class Link {
public:
    Elem element;
    Link *next;
    Link(const Elem& elemval, Link* nextval = NULL) {
        element = elemval;
        next = nextval;
    }
    Link(Link* nextval = NULL) {
        next = nextval;
    }
};

// 链表模板类（用于邻接表）
template <class Elem>
class LList {
public:
    Link<Elem>* head;
    LList() {
        head = new Link<Elem>();
    }
    ~LList() {
        // 析构函数，释放链表内存
        Link<Elem>* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// 图基类
class Graph {
protected:
    int numVertex;  // 顶点数
    int numEdge;    // 边数
    int *Indegree;  // 每个顶点的入度数组

public:
    Graph(int numVert) {
        numVertex = numVert;
        numEdge = 0;
        Indegree = new int[numVertex];
        for (int i = 0; i < numVertex; i++)
            Indegree[i] = 0;
    }
    
    virtual ~Graph() {
        delete[] Indegree;
    }
    
    virtual Edge FirstEdge(int oneVertex) = 0;
    virtual Edge NextEdge(Edge preEdge) = 0;
    virtual void setEdge(int from, int to, int weight) = 0;
    virtual void delEdge(int from, int to) = 0;
    
    int VerticesNum() { return numVertex; }
    int EdgesNum() { return numEdge; }
};

// 基于邻接表的图实现
class Graphl : public Graph {
private:
    LList<listUnit>* graList;  // 邻接表数组
public:
    Graphl(int numVert) : Graph(numVert) {
        graList = new LList<listUnit>[numVertex];
    }
    
    ~Graphl() {
        delete[] graList;
    }
    
    // 获取指定顶点的第一条边
    Edge FirstEdge(int oneVertex) {
        Edge myEdge;
        myEdge.from = oneVertex;
        Link<listUnit>* temp = graList[oneVertex].head;
        if (temp->next != NULL) {
            myEdge.to = temp->next->element.vertex;
            myEdge.weight = temp->next->element.weight;
        } else {
            myEdge.to = -1;  // 表示没有边
            myEdge.weight = 0;
        }
        return myEdge;
    }
    
    // 获取前一条边的下一条边
    Edge NextEdge(Edge preEdge) {
        Edge myEdge;
        myEdge.from = preEdge.from;
        Link<listUnit>* temp = graList[preEdge.from].head;
        
        // 找到前一条边的位置
        while (temp->next != NULL && temp->next->element.vertex <= preEdge.to) {
            temp = temp->next;
        }
        
        if (temp->next != NULL) {
            myEdge.to = temp->next->element.vertex;
            myEdge.weight = temp->next->element.weight;
        } else {
            myEdge.to = -1;  // 表示没有下一条边
            myEdge.weight = 0;
        }
        return myEdge;
    }
    
    // 设置边（添加或更新边）
    void setEdge(int from, int to, int weight) {
        // 检查顶点是否有效
        if (from < 0 || from >= numVertex || to < 0 || to >= numVertex) {
            return;
        }
        
        Link<listUnit>* temp = graList[from].head;
        
        // 查找插入位置
        while (temp->next != NULL && temp->next->element.vertex < to) {
            temp = temp->next;
        }
        
        // 如果边已存在，更新权重
        if (temp->next != NULL && temp->next->element.vertex == to) {
            temp->next->element.weight = weight;
            return;
        }
        
        // 插入新边
        Link<listUnit>* newNode = new Link<listUnit>();
        newNode->element.vertex = to;
        newNode->element.weight = weight;
        newNode->next = temp->next;
        temp->next = newNode;
        
        numEdge++;
        Indegree[to]++;
    }
    
    // 删除边
    void delEdge(int from, int to) {
        // 检查顶点是否有效
        if (from < 0 || from >= numVertex || to < 0 || to >= numVertex) {
            return;
        }
        
        Link<listUnit> *temp = graList[from].head;
        
        // 查找要删除的边
        while (temp->next != NULL && temp->next->element.vertex < to) {
            temp = temp->next;
        }
        
        // 如果找到要删除的边
        if (temp->next != NULL && temp->next->element.vertex == to) {
            Link<listUnit>* other = temp->next->next;
            delete temp->next;
            temp->next = other;
            numEdge--;
            Indegree[to]--;
        }
    }
};

// 可以添加一个简单的测试函数
int main() {
    // 创建一个包含5个顶点的图
    Graphl g(5);
    
    // 添加一些边
    g.setEdge(0, 1, 10);
    g.setEdge(0, 2, 20);
    g.setEdge(1, 3, 30);
    g.setEdge(2, 3, 40);
    g.setEdge(3, 4, 50);
    
    cout << "图中有 " << g.EdgesNum() << " 条边" << endl;
    
    // 测试获取边
    Edge e = g.FirstEdge(0);
    while (e.to != -1) {
        cout << "边: " << e.from << " -> " << e.to << " 权重: " << e.weight << endl;
        e = g.NextEdge(e);
    }
    // 删除一条边
    g.delEdge(0, 1);
    cout << "删除边后，图中有 " << g.EdgesNum() << " 条边" << endl;
    
    return 0;
}