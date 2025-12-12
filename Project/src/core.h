#pragma once
#include <vector>
#include <memory>
#include <string>
#include <random>

struct Vec2i {
    int x{0}, y{0};
    Vec2i() = default;
    Vec2i(int xx, int yy) : x(xx), y(yy) {}
    bool operator==(const Vec2i& other) const { return x == other.x && y == other.y; }
    bool operator!=(const Vec2i& other) const { return !(*this == other); }
};

enum class Side {
    A,
    B
};

enum class TileType {
    Plain,
    Mountain,
    River
};

enum class UnitType {
    Melee,
    Ranged,
    Tank
};

struct UnitStats {
    int maxHP;          // 最大生命值
    int attack;         // 攻击力
    int attackRange;   // 格子范围
    float moveSpeed;   // 格/回合（这里可以简单用 1）
    int armor;          // 伤害减免
    int visionRange;   // 视野半径（曼哈顿距离）
};

struct GameConfig {
    int mapWidth{30};
    int mapHeight{20};
    int baseHP{500};
    int maxUnitsPerSide{50};
};
