#pragma once
#include <boost/asio.hpp>
#include <thread>
#include <vector>
#include <map>
#include "message.h"

using boost::asio::ip::tcp;

class NetworkManager {
public:
    NetworkManager(boost::asio::io_context& ioContext);
    ~NetworkManager();

    void StartServer(uint16_t port);
    void ConnectToServer(const std::string& host, uint16_t port);

    void SendMessage(const Message& message);
    void ProcessMessages();

    // 回调函数
    void SetOnMessageReceived(std::function<void(const Message&)> callback);

private:
    void AcceptClient();
    void ReadMessage(tcp::socket& socket);
    void HandleMessage(tcp::socket& socket, const Message& message);

    boost::asio::io_context& ioContext_;
    std::unique_ptr<tcp::acceptor> acceptor_;
    std::vector<std::unique_ptr<tcp::socket>> clients_;
    std::thread ioThread_;
    std::function<void(const Message&)> onMessageReceived_;
};