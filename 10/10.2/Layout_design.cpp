#include <iostream>
#include <vector>
#include <unordered_map>
#include <cstdlib>
#include <ctime>

using namespace std;

// 矩形数据结构
struct Rect {
    int id;   // 编号 0..N-1
    int x1;   // 左下角 x
    int y1;   // 左下角 y
    int x2;   // 右上角 x = x1 + w
    int y2;   // 右上角 y = y1 + h
};

// 并查集
class UnionFind {
private:
    vector<int> parent;
    vector<int> rankv;   // 树的高度（秩）
public:
    UnionFind(int n) : parent(n), rankv(n, 0) {
        for (int i = 0; i < n; ++i)
            parent[i] = i;
    }

    // 带路径压缩的查找
    int find(int x) {
        // 实现路径压缩版本的 find
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    // 按秩合并
    void unite(int x, int y) {
        // 先找到两个元素的根，再根据 rankv 决定谁当父亲
        int rx = find(x), ry = find(y);
        if (rx == ry) return;
        if (rankv[rx] < rankv[ry]) swap(rx, ry);
        parent[ry] = rx;
        if (rankv[rx] == rankv[ry]) ++rankv[rx];

    }
};

// 辅助函数：随机生成矩形
Rect randomRect(int id, int boardSize, int maxW, int maxH) {
    // 简单使用 rand()，保证矩形在大板图范围内
    int w = 1 + rand() % maxW;
    int h = 1 + rand() % maxH;
    int x1 = rand() % (boardSize - w + 1);
    int y1 = rand() % (boardSize - h + 1);
    Rect r;
    r.id = id;
    r.x1 = x1;
    r.y1 = y1;
    r.x2 = x1 + w;
    r.y2 = y1 + h;
    return r;
}

// 判断矩形是否“至少一点接触”
bool isConnected(const Rect& a, const Rect& b) {
    // 矩形接触 / 相交判断
    if (a.x2 < b.x1) return false; // A 完全在 B 左边
    if (b.x2 < a.x1) return false; // A 完全在 B 右边
    if (a.y2 < b.y1) return false; // A 完全在 B 下边
    if (b.y2 < a.y1) return false; // A 完全在 B 上边
    else return true;
}

// 构建线网
int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    const int BOARD_SIZE = 10000;  // 版图大小
    const int N = 20;           // 矩形数

    vector<Rect> rects;
    rects.reserve(N);

    // 随机生成 N 个矩形
    for (int i = 0; i < N; ++i) {
        Rect r = randomRect(i, BOARD_SIZE, 1000, 1000); // maxW/maxH 可调
        rects.push_back(r);
    }

    // 初始化并查集
    UnionFind uf(N);

    // 两两判断并合并（线网构建）
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            // 如果 rects[i] 和 rects[j] 至少一点接触，则合并
            if (isConnected(rects[i], rects[j])) {
                uf.unite(i, j);
            }
        }
    }

    // 按根节点分组
    unordered_map<int, vector<int>> nets; // root -> list of rect ids
    for (int i = 0; i < N; ++i) {
        // 找到每个矩形所属集合的根，把它放入对应 vector 中
        int root = uf.find(i);
        nets[root].push_back(i);
    }

    // 结果输出
    int netId = 0;
    for (auto &kv : nets) {
        cout << "Net " << netId++ << ": ";
        // kv.first 是根编号，kv.second 是该线网中的矩形编号列表
        for (int rectId : kv.second) {
            cout << rectId << " ";
        }
        cout << "\n";
    }

    return 0;
}
