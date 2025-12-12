#include "world.h"
#include <iostream>
#include <algorithm>
#include "message.h"

World::World(const GameConfig& cfg)
    : config(cfg),
      map(cfg.mapWidth, cfg.mapHeight),
      pathfinder(map),
      rng(std::random_device{}()),
      networkManager_(ioContext_),
      threadManager_(4) {  // 使用4个工作线程
    // 设置网络消息处理回调
    networkManager_.SetOnMessageReceived([this](const Message& message) {
        HandleNetworkMessage(message);
    });
}

void World::Init() {
    map.GenerateRandomTerrain(rng);

    // 放置两个基地
    entities.push_back(std::make_unique<Base>(Side::A, Vec2i{1, 1}, config.baseHP, rng));
    entities.push_back(std::make_unique<Base>(Side::B, Vec2i{config.mapWidth - 2, config.mapHeight - 2}, config.baseHP, rng));
}

Base* World::GetBase(Side s) {
    for (auto& e : entities) {
        if (auto b = dynamic_cast<Base*>(e.get())) {
            if (b->GetSide() == s) return b;
        }
    }
    return nullptr;
}

UnitStats World::GetDefaultStats(UnitType type) const {
    UnitStats st{};
    switch (type) {
        case UnitType::Melee:
            st.maxHP = 50;
            st.attack = 10;
            st.attackRange = 1;
            st.moveSpeed = 1.0f;
            st.armor = 2;
            st.visionRange = 5;
            break;
        case UnitType::Ranged:
            st.maxHP = 40;
            st.attack = 8;
            st.attackRange = 3;
            st.moveSpeed = 1.0f;
            st.armor = 1;
            st.visionRange = 7;
            break;
        case UnitType::Tank:
            st.maxHP = 120;
            st.attack = 15;
            st.attackRange = 1;
            st.moveSpeed = 0.5f;
            st.armor = 5;
            st.visionRange = 4;
            break;
    }
    return st;
}

void World::SpawnUnit(UnitType type, Side side, Vec2i nearPos) {
    // 简单：在 nearPos 附近找一个可行走格子
    const int radius = 3;
    for (int r = 0; r <= radius; ++r) {
        for (int dy = -r; dy <= r; ++dy) {
            for (int dx = -r; dx <= r; ++dx) {
                Vec2i np{ nearPos.x + dx, nearPos.y + dy };
                if (!map.IsWalkable(np.x, np.y)) continue;
                // 这里暂时允许重叠站位，也可以再检查是否已有单位占用
                UnitStats stats = GetDefaultStats(type);
                entities.push_back(std::make_unique<Unit>(side, np, type, stats));
                return;
            }
        }
    }
    // 找不到合适位置就放弃生成
}

void World::HandleNetworkMessage(const Message& message) {
    switch (message.header.type) {
        case MessageType::Connect:
            std::cout << "Client connected" << std::endl;
            break;
        case MessageType::UnitOrder:
            // 处理单位命令
            break;
        case MessageType::SpawnUnit:
            // 处理生成单位请求
            break;
        case MessageType::Attack:
            // 处理攻击请求
            break;
        case MessageType::Disconnect:
            std::cout << "Client disconnected" << std::endl;
            break;
        default:
            break;
    }
}

// 修改Update方法以支持多线程处理
void World::Update(float deltaTime) {
    // 实体更新任务列表
    std::vector<std::future<void>> updateFutures;
    
    // 将实体更新任务提交到线程池
    for (auto& e : entities) {
        if (e->IsAlive()) {
            updateFutures.push_back(threadManager_.Submit([this, &e, deltaTime]() {
                e->Update(*this, deltaTime);
            }));
        }
    }
    
    // 等待所有实体更新完成
    for (auto& future : updateFutures) {
        future.get();
    }
    
    // 检查胜利条件（主线程执行）
    CheckVictory();
    
    // 同步游戏状态到客户端
    // 这里可以序列化游戏状态并发送给所有客户端
}

void World::RenderText() const {
    // 构建字符缓冲区
    std::vector<std::string> buf(map.GetHeight(), std::string(map.GetWidth(), '.'));

    // 先画地形
    for (int y = 0; y < map.GetHeight(); ++y) {
        for (int x = 0; x < map.GetWidth(); ++x) {
            char c = '.';
            TileType t = map.At(x, y).type;
            if (t == TileType::Mountain) c = '#';
            else if (t == TileType::River) c = '~';
            buf[y][x] = c;
        }
    }

    // 再画实体（基地、士兵）
    for (auto& e : entities) {
        if (!e->IsAlive()) continue;
        Vec2i p = e->GetPos();
        if (!map.InBounds(p.x, p.y)) continue;

        char c = '?';

        if (auto b = dynamic_cast<Base*>(e.get())) {
            c = (b->GetSide() == Side::A) ? 'A' : 'B';
        } else if (auto u = dynamic_cast<Unit*>(e.get())) {
            if (u->GetSide() == Side::A) {
                switch (u->GetUnitType()) {
                    case UnitType::Melee:  c = 'M'; break;
                    case UnitType::Ranged: c = 'R'; break;
                    case UnitType::Tank:   c = 'T'; break;
                }
            } else {
                switch (u->GetUnitType()) {
                    case UnitType::Melee:  c = 'm'; break;
                    case UnitType::Ranged: c = 'r'; break;
                    case UnitType::Tank:   c = 't'; break;
                }
            }
        }

        buf[p.y][p.x] = c;
    }

    // 输出
    for (int y = 0; y < map.GetHeight(); ++y) {
        std::cout << buf[y] << "\n";
    }
    std::cout << "------------------------\n";
}

bool World::CanMoveTo(Vec2i pos) const {
    if (!map.IsWalkable(pos.x, pos.y)) return false;
    // 简化：不检查是否有其他单位占用（可以后续再加）
    return true;
}

std::vector<Vec2i> World::FindPath(Vec2i start, Vec2i goal) {
    return pathfinder.FindPath(start, goal);
}

Entity* World::FindNearestEnemy(const Entity& self, int maxDist) {
    Entity* best = nullptr;
    int bestDist = maxDist + 1;
    for (auto& e : entities) {
        if (!e->IsAlive()) continue;
        if (e->GetSide() == self.GetSide()) continue;
        Vec2i p = e->GetPos();
        int dist = std::abs(p.x - self.GetPos().x) + std::abs(p.y - self.GetPos().y);
        if (dist <= maxDist && dist < bestDist) {
            bestDist = dist;
            best = e.get();
        }
    }
    return best;
}

void World::GiveRandomMoveOrder(Unit& unit) {
    std::uniform_int_distribution<int> dirDist(0, 3);
    Vec2i dirs[4] = { {1,0}, {-1,0}, {0,1}, {0,-1} };
    Vec2i p = unit.GetPos();

    for (int i = 0; i < 4; ++i) {
        Vec2i d = dirs[dirDist(rng)];
        Vec2i np{ p.x + d.x, p.y + d.y };
        if (CanMoveTo(np)) {
            std::vector<Vec2i> path{ np };
            unit.SetPath(path);
            return;
        }
    }
}

void World::RecordAttack(const Entity& attacker, const Entity& target, int damage) {
    std::string atkSide = (attacker.GetSide() == Side::A) ? "A" : "B";
    std::string tgtSide = (target.GetSide() == Side::A) ? "A" : "B";
    std::string tgtType = (dynamic_cast<const Base*>(&target) != nullptr) ? "base" : "unit";

    AttackRecord rec;
    rec.description = "Side " + atkSide + " attacked " + tgtType + " of side " + tgtSide
        + " at (" + std::to_string(target.GetPos().x) + "," + std::to_string(target.GetPos().y) + ")"
        + " for " + std::to_string(damage) + " damage.";
    attackLog.push_back(rec);
}

void World::CheckVictory() {
    Base* a = GetBase(Side::A);
    Base* b = GetBase(Side::B);

    if ((!a || !a->IsAlive()) && (!b || !b->IsAlive())) {
        // 理论上很难同时死，但这里简单判为平局，记录 A 胜
        gameOver = true;
        winner = Side::A;
    } else if (!a || !a->IsAlive()) {
        gameOver = true;
        winner = Side::B;
    } else if (!b || !b->IsAlive()) {
        gameOver = true;
        winner = Side::A;
    }
}