#include "unit.h"
#include "world.h"
#include <cmath>
#include <algorithm>

Unit::Unit(Side s, Vec2i pos, UnitType type, const UnitStats& st)
    : Entity(s, pos, st.maxHP), unitType(type), stats(st) {}

void Unit::SetPath(const std::vector<Vec2i>& newPath) {
    path = newPath;
    pathIndex = 0;
    if (!path.empty()) {
        state = UnitState::Moving;
    } else {
        state = UnitState::Idle;
    }
}

void Unit::Update(World& world, float deltaTime) {
    if (!IsAlive()) return;
    SimpleAI(world, deltaTime);
}

void Unit::SimpleAI(World& world, float deltaTime) {
    // 1. 查找视野内最近的敌人
    Entity* nearestEnemy = world.FindNearestEnemy(*this, stats.visionRange);

    if (nearestEnemy) {
        int dx = nearestEnemy->GetPos().x - position.x;
        int dy = nearestEnemy->GetPos().y - position.y;
        int dist = std::abs(dx) + std::abs(dy); // 曼哈顿距离

        // 2. 在攻击范围内 -> 攻击
        if (dist <= stats.attackRange) {
            state = UnitState::Attacking;
            TryAttack(world);
            return;
        } else {
            // 3. 不在攻击范围 -> 寻路过去
            auto newPath = world.FindPath(position, nearestEnemy->GetPos());
            if (!newPath.empty()) {
                SetPath(newPath);
            }
        }
    } else {
        // 4. 视野内没有敌人 -> 随机移动（基础随机策略）
        if (state == UnitState::Idle) {
            world.GiveRandomMoveOrder(*this);
        }
    }

    // 5. 沿路径移动
    MoveStep(world);
}

void Unit::TryAttack(World& world) {
    Entity* target = world.FindNearestEnemy(*this, stats.attackRange);
    if (!target) {
        state = UnitState::Idle;
        return;
    }

    // 简单伤害模型：damage = attack - armor（不小于 0）
    int raw = stats.attack - stats.armor; // 这里 armor 可以是对方防御等的简化，也可后续改进
    int damage = std::max(1, raw);       // 至少 1 点伤害

    world.RecordAttack(*this, *target, damage);
    target->TakeDamage(damage);
}

void Unit::MoveStep(World& world) {
    if (path.empty() || pathIndex >= path.size()) {
        state = UnitState::Idle;
        return;
    }

    // 简化移动：每回合走 1 格（可以用 moveSpeed 和 deltaTime 进一步细化）
    moveAccumulator += stats.moveSpeed;
    if (moveAccumulator >= 1.0f) {
        moveAccumulator = 0.0f;

        Vec2i nextPos = path[pathIndex];
        if (world.CanMoveTo(nextPos)) {
            SetPos(nextPos);
            ++pathIndex;
        } else {
            // 目标格不可走，停止并等待下一次重新规划
            state = UnitState::Idle;
        }
    }
}
