#pragma once
#include "entity.h"
#include "core.h"
#include <vector>

class World;

enum class UnitState {
    Idle,
    Moving,
    Attacking
};

class Unit : public Entity {
public:
    Unit(Side s, Vec2i pos, UnitType type, const UnitStats& stats);

    void Update(World& world, float deltaTime) override;

    UnitType GetUnitType() const { return unitType; }
    void SetPath(const std::vector<Vec2i>& newPath);

protected:
    void SimpleAI(World& world, float deltaTime);
    void TryAttack(World& world);
    void MoveStep(World& world);

    UnitType unitType;
    UnitStats stats;

    UnitState state{UnitState::Idle};
    std::vector<Vec2i> path; // A* 结果路径
    size_t pathIndex{0};
    float moveAccumulator{0.0f}; // 控制移动速度
};
