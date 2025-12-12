#include "base.h"
#include "world.h"

Base::Base(Side s, Vec2i pos, int hp, std::mt19937& r)
    : Entity(s, pos, hp), spawnTimer(0.0f), rng(r) {}

void Base::Update(World& world, float deltaTime) {
    if (!IsAlive()) return;

    spawnTimer += deltaTime;

    // 每 3 秒尝试造一个兵
    if (spawnTimer >= 3.0f) {
        spawnTimer = 0.0f;
        std::uniform_int_distribution<int> typeDist(0, 2);
        UnitType type = static_cast<UnitType>(typeDist(rng));
        world.SpawnUnit(type, side, position);
    }
}
