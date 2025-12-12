#include "map.h"
#include <random>

GameMap::GameMap(int w, int h)
    : width(w), height(h), tiles(w * h) {}

void GameMap::GenerateRandomTerrain(std::mt19937& rng) {
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float r = dist(rng);
            Tile& t = At(x, y);
            if (r < 0.10f) {
                t.type = TileType::Mountain;
                t.walkable = false;
            } else if (r < 0.20f) {
                t.type = TileType::River;
                t.walkable = false;
            } else {
                t.type = TileType::Plain;
                t.walkable = true;
            }
        }
    }
}
