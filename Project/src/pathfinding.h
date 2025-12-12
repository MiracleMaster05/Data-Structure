#pragma once
#include "core.h"
#include "map.h"
#include <vector>

class AStarPathfinder {
public:
    AStarPathfinder(const GameMap& m);

    // 找不到路径则返回空 vector
    std::vector<Vec2i> FindPath(Vec2i start, Vec2i goal);

private:
    const GameMap& map;
};
