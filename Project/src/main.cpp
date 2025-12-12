#include "world.h"
#include <chrono>
#include <thread>
#include <iostream>

int main() {
    GameConfig cfg;
    World world(cfg);
    world.Init();
    
    // 启动网络服务器
    world.GetNetworkManager().StartServer(8080);
    
    int turn = 0;
    const int maxTurns = 2000;

    while (!world.IsGameOver() && turn < maxTurns) {
        world.Update(1.0f);    // 每回合 deltaTime = 1
        world.RenderText();    // 字符显示当前状态

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        ++turn;
    }

    if (world.IsGameOver()) {
        Side winner = world.GetWinner();
        std::cout << "Game Over! Winner is Side "
                  << (winner == Side::A ? "A" : "B") << "\n";
        std::cout << "Victory details (attack log):\n";
        for (const auto& rec : world.GetAttackLog()) {
            std::cout << rec.description << "\n";
        }
    } else {
        std::cout << "Game stopped without winner (turn limit reached).\n";
    }

    return 0;
}

// int main() {
//     boost::asio::io_context io;
//     std::cout << "Boost.Asio OK\n";
//     return 0;
// }
