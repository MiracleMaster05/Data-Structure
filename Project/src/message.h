#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include "core.h"

enum class MessageType {
    Connect,
    Disconnect,
    GameState,
    EntityUpdate,
    UnitOrder,
    SpawnUnit,
    Attack,
    GameOver
};

struct MessageHeader {
    MessageType type;
    uint32_t size;
};

struct Message {
    MessageHeader header;
    std::vector<uint8_t> body;
};

// 序列化函数
std::vector<uint8_t> SerializeVec2i(const Vec2i& vec);
Vec2i DeserializeVec2i(const uint8_t* data);

std::vector<uint8_t> SerializeEntityState(const Entity* entity);
// 其他序列化函数...