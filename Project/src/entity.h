#pragma once
#include "core.h"

class World; // 前向声明

class Entity {
public:
    Entity(Side s, Vec2i pos, int maxHP)
        : side(s), position(pos), hp(maxHP), maxHP(maxHP) {}

    virtual ~Entity() = default;

    virtual void Update(World& world, float deltaTime) = 0;

    bool IsAlive() const { return hp > 0; }
    Side GetSide() const { return side; }
    Vec2i GetPos() const { return position; }

    void SetPos(Vec2i p) { position = p; }

    void TakeDamage(int dmg) {
        hp -= dmg;
        if (hp < 0) hp = 0;
    }

    int GetHP() const { return hp; }
    int GetMaxHP() const { return maxHP; }

protected:
    Side side;
    Vec2i position;
    int hp;
    int maxHP;
};
