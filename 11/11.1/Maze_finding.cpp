#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 迷宫求解类：判断是否有路 / 输出所有路径
class MazeSolver {
public:
    int n, m;                        // 行数、列数
    vector<string> grid;             // 迷宫网格：'.' 为可走，'#' 为墙
    vector<vector<bool>> visited;    // 访问标记
    int dx[4] = {1, 0, -1, 0};       // 四个方向：下、右、上、左
    int dy[4] = {0, 1, 0, -1};

    // 用于“所有路径”任务
    vector<pair<int,int>> path;                          // 当前路径
    vector<vector<pair<int,int>>> allPaths;              // 所有完整路径

    // 设计输入
    void readInput() {
        cout << "Enter maze dimensions (n m):" << endl;
        cin >> n >> m;
        grid.resize(n);
        cout << "Enter the maze grid(each row as a string):" << endl;
        for (int i = 0; i < n; ++i) {
            cin >> grid[i];
        }
        visited.assign(n, vector<bool>(m, false));
        //打印输入的迷宫
        cout << "Maze grid:\n";
        for (const auto& row : grid) {
            cout << row << endl;
        }
    }

    // 判断坐标是否在合法范围内
    bool inBounds(int x, int y) {
        return x >= 0 && x < n && y >= 0 && y < m;
    }

    // 判断是否存在路径
    bool dfsExist(int x, int y) {
        // 处理非法情况，直接返回 false：
        if (!inBounds(x, y) || grid[x][y] == '#' || visited[x][y]) {
        return false;
        }
        // 若到达终点 (n-1, m-1)，直接返回 true。
        if (x == n - 1 && y == m - 1) {
        return true;
        }
        visited[x][y] = true;
        // 如果某个方向 dfsExist(nx, ny) 返回 true，
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            if (dfsExist(nx, ny)) {
                return true;
            }
        }
        visited[x][y] = false;
        return false;
    }

    // 枚举所有从 (0,0) 到 (n-1,m-1) 的路径
    void dfsAll(int x, int y) {
        // 处理非法情况
        if (!inBounds(x, y) || grid[x][y] == '#' || visited[x][y]) {
            return;
        }
        // 进入当前格子
        path.push_back({x, y}); // 记录当前格子到堆栈路径中
        visited[x][y] = true;
        // 如果 (x, y) 是终点：
        if (x == n - 1 && y == m - 1) {
            allPaths.push_back(path);
            visited[x][y] = false;
            path.pop_back();
            return;
        }
        // 否则继续向四个方向扩展：(递归)
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + dx[dir];
            int ny = y + dy[dir];
            dfsAll(nx, ny);
        }
        // 回溯：撤销当前格子状态
        visited[x][y] = false;
        path.pop_back();
    }

    // 对外统一接口：判断是否有路，输出所有路径
    void solve() {
        // 先用 dfsExist 判断是否有路
        bool canReach = dfsExist(0, 0);

        if (!canReach) {
            cout << "No path exists.\n";
            return;
        }

        // 若存在路径，输出 yes，并进一步求所有路径（荣誉部分）
        cout << "Path(s) exist:\n";

        // 为了求所有路径，需要重置 visited 和路径容器
        visited.assign(n, vector<bool>(m, false));
        path.clear();
        allPaths.clear();

        dfsAll(0, 0);

        // 打印所有路径（可根据需要自行美化格式）
        for (const auto& p : allPaths) {
            for (size_t i = 0; i < p.size(); ++i) {
                cout << "(" << p[i].first << "," << p[i].second << ")";
                if (i + 1 < p.size()) cout << " -> ";
            }
            cout << "\n";
        }
    }
};

int main() {

    MazeSolver solver;
    solver.readInput();
    solver.solve();

    return 0;
}
