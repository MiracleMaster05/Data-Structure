#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Graph {
    int n;
    vector<vector<int>> adj; // 邻接表表示

    Graph(int n) : n(n), adj(n) {}  // 构造函数，初始化 n 个点的图

    void addEdge(int u, int v) {
        adj[u].push_back(v); // 有向边 u -> v
    }

    // DFS
    void dfs(int u, vector<bool>& visited) {
        // 标记当前点已访问
        visited[u] = true;
        // 遍历所有邻接点 v，如果没访问过，就递归 dfs(v)
        for (int v : adj[u]) {
            if (!visited[v]) dfs(v, visited);
        }
    }

    // 暴力找所有根
    vector<int> findRootsDFS() {
        vector<int> roots;
        vector<bool> visited(n);

        for (int s = 0; s < n; ++s) {
            // visited 全部置为 false
            fill(visited.begin(), visited.end(), false);
            // 从 s 开始 DFS
            dfs(s, visited);
            // 检查是否所有点都被访问
            bool allVisited = true;
            for (int i = 0; i < n; ++i) {
                if (!visited[i]) {
                    allVisited = false;
                    break;
                }
            }
            if (allVisited) roots.push_back(s);
        }
        return roots;
    }
};

int main() {
    // int n, m;
    // cout << "Enter number of nodes and edges: ";
    // cin >> n >> m; // 输入点数和边数
    // Graph g(n);

    // for (int i = 0; i < m; ++i) {
    //     int u, v;
    //     cin >> u >> v;
    //     g.addEdge(u, v);
    // }
    int n = 6;
    Graph g(n);
    // 示例图：0 -> 1, 0 -> 2, 1 -> 3, 2 -> 4,
    // 5 -> 1, 5 -> 2, 5 -> 0, 0 -> 5
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(5, 1); 
    g.addEdge(5, 2);
    g.addEdge(5, 0); 
    g.addEdge(0, 5);

    vector<int> roots = g.findRootsDFS();

    if (roots.empty()) {
        cout << "No root exists.\n";
    } else {
        sort(roots.begin(), roots.end()); // 排序根节点
        cout << "Roots: ";
        for (int x : roots) cout << x << " ";
        cout << "\n";
    }

    return 0;
}
