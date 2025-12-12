#include <iostream>
#include <vector>
using namespace std;

// 在邻接矩阵 G 中判断是否存在一个“漏”顶点
// 若存在，返回 true，并通过 sink 返回该顶点下标编号
// 若不存在，返回 false
bool hasLeakVertex(const vector<vector<int>>& G, int& sink) {
    int n = G.size();
    vector<int> indeg(n, 0);   // 入度
    vector<int> outdeg(n, 0);  // 出度

    // 统计每个顶点的入度和出度
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            // 更新 outdeg[i] 和 indeg[j]
            if (G[i][j] == 1) {
                outdeg[i]++;
                indeg[j]++;
            }
        }
    }

    // 检查是否存在“漏”顶点：
    sink = -1;  // 初始设为不存在
    for (int i = 0; i < n; ++i) {
        // 判断 outdeg[i] 和 indeg[i] 是否满足“漏”的定义
        // 若满足，则设置 sink = i，并返回 true
        if (outdeg[i] == 0 && indeg[i] == n - 1) {
            sink = i;
            return true;
        }
    }
    // 循环结束仍未找到，则不存在漏
    return false;
}

int main() {
    int n=4;
    cout << "Matrix size: " << n << endl;
    // cin >> n;  // 顶点数

    // 读入邻接矩阵
    vector<vector<int> > G(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << "input (0 or 1): G[" << i << "][" << j << "] = ";
            cin >> G[i][j];  // 输入 G[i][j]
            if (G[i][j] != 0 && G[i][j] != 1) {
                cerr << "Invalid input! Please enter 0 or 1." << endl;
                return 1;
            }
        }
    }

    int sinkVertex;
    if (hasLeakVertex(G, sinkVertex)) {
        cout << "Vertex " << sinkVertex+1 << " is a leak vertex." << endl;
        // 此处下标是 0..n-1
    } else {
        cout << "No leak vertex." << endl;
    }

    return 0;
}
