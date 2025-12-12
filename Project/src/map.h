#pragma once
#include "core.h"

struct Tile {
    TileType type{TileType::Plain};
    bool walkable{true};
};

class GameMap {
public:
    GameMap(int w, int h);

    int GetWidth() const { return width; }
    int GetHeight() const { return height; }

    bool InBounds(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

    Tile& At(int x, int y) {
        return tiles[y * width + x];
    }

    const Tile& At(int x, int y) const {
        return tiles[y * width + x];
    }

    bool IsWalkable(int x, int y) const {
        return InBounds(x, y) && At(x, y).walkable;
    }

    // 随机生成障碍物
    void GenerateRandomTerrain(std::mt19937& rng);

private:
    int width, height;
    std::vector<Tile> tiles;
};
