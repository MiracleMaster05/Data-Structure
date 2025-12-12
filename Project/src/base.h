#pragma once
#include "entity.h"
#include "core.h"
#include <random>

class World;

class Base : public Entity {
public:
    Base(Side s, Vec2i pos, int hp, std::mt19937& rng);

    void Update(World& world, float deltaTime) override;

private:
    float spawnTimer{0.0f};
    std::mt19937& rng;
};
