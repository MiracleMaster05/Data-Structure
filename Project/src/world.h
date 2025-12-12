#pragma once
#include "core.h"
#include "map.h"
#include "entity.h"
#include "base.h"
#include "unit.h"
#include "pathfinding.h"
#include "network_manager.h"
#include "thread_manager.h"
#include <memory>
#include <random>
#include <vector>
#include <string>
#include <boost/asio.hpp>

struct AttackRecord {
    std::string description;
};

class World {
public:
    World(const GameConfig& cfg);

    void Init();
    void Update(float deltaTime);
    void RenderText() const;

    bool IsGameOver() const { return gameOver; }
    Side GetWinner() const { return winner; }
    const std::vector<AttackRecord>& GetAttackLog() const { return attackLog; }

    // Base / Unit 管理
    void SpawnUnit(UnitType type, Side side, Vec2i nearPos);
    Entity* FindNearestEnemy(const Entity& self, int maxDist);
    bool CanMoveTo(Vec2i pos) const;

    std::vector<Vec2i> FindPath(Vec2i start, Vec2i goal);
    void GiveRandomMoveOrder(Unit& unit);

    void RecordAttack(const Entity& attacker, const Entity& target, int damage);

    GameMap& GetMap() { return map; }
    const GameMap& GetMap() const { return map; }

    Base* GetBase(Side s);
    
    // 网络和多线程相关
    NetworkManager& GetNetworkManager() { return networkManager_; }
    ThreadManager& GetThreadManager() { return threadManager_; }
    
    // 网络消息处理
    void HandleNetworkMessage(const Message& message);

private:
    void CheckVictory();
    UnitStats GetDefaultStats(UnitType type) const;

    GameConfig config;
    GameMap map;
    AStarPathfinder pathfinder;
    std::vector<std::unique_ptr<Entity>> entities;
    std::mt19937 rng;

    bool gameOver{false};
    Side winner{Side::A};
    std::vector<AttackRecord> attackLog;
    
    // 网络和多线程组件
    boost::asio::io_context ioContext_;
    NetworkManager networkManager_;
    ThreadManager threadManager_;
};