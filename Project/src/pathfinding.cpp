#include "pathfinding.h"
#include <queue>
#include <unordered_map>
#include <cmath>
#include <algorithm>

struct Node {
    Vec2i pos;
    int g;
    int f;
};

struct NodeCmp {
    bool operator()(const Node& a, const Node& b) const {
        return a.f > b.f; // f 小优先
    }
};

static int Heuristic(const Vec2i& a, const Vec2i& b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

struct Vec2iHash {
    std::size_t operator()(const Vec2i& v) const noexcept {
        return (std::hash<int>()(v.x) << 1) ^ std::hash<int>()(v.y);
    }
};

AStarPathfinder::AStarPathfinder(const GameMap& m)
    : map(m) {}

std::vector<Vec2i> AStarPathfinder::FindPath(Vec2i start, Vec2i goal) {
    if (start == goal) {
        return {}; // 已在目标位置，无需移动
    }

    std::priority_queue<Node, std::vector<Node>, NodeCmp> open;
    std::unordered_map<Vec2i, int, Vec2iHash> gScore;
    std::unordered_map<Vec2i, Vec2i, Vec2iHash> cameFrom;

    gScore[start] = 0;
    open.push({ start, 0, Heuristic(start, goal) });

    const Vec2i dirs[4] = { {1,0}, {-1,0}, {0,1}, {0,-1} };

    while (!open.empty()) {
        Node current = open.top();
        open.pop();

        if (current.pos == goal) {
            // 回溯路径
            std::vector<Vec2i> path;
            Vec2i cur = goal;
            while (cur != start) {
                path.push_back(cur);
                cur = cameFrom[cur];
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (auto d : dirs) {
            Vec2i next{ current.pos.x + d.x, current.pos.y + d.y };
            if (!map.IsWalkable(next.x, next.y)) continue;

            int tentativeG = current.g + 1;
            auto it = gScore.find(next);
            if (it == gScore.end() || tentativeG < it->second) {
                gScore[next] = tentativeG;
                int f = tentativeG + Heuristic(next, goal);
                open.push({ next, tentativeG, f });
                cameFrom[next] = current.pos;
            }
        }
    }

    return {}; // 无路径
}
