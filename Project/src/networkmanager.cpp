#include "network_manager.h"
#include <iostream>

NetworkManager::NetworkManager(boost::asio::io_context& ioContext)
    : ioContext_(ioContext) {}

NetworkManager::~NetworkManager() {
    if (ioThread_.joinable()) {
        ioContext_.stop();
        ioThread_.join();
    }
}

void NetworkManager::StartServer(uint16_t port) {
    acceptor_ = std::make_unique<tcp::acceptor>(ioContext_, tcp::endpoint(tcp::v4(), port));
    AcceptClient();
    
    ioThread_ = std::thread([this]() {
        ioContext_.run();
    });
}

void NetworkManager::ConnectToServer(const std::string& host, uint16_t port) {
    auto socket = std::make_unique<tcp::socket>(ioContext_);
    socket->connect(tcp::endpoint(boost::asio::ip::address::from_string(host), port));
    clients_.push_back(std::move(socket));
    ReadMessage(*clients_.back());
    
    ioThread_ = std::thread([this]() {
        ioContext_.run();
    });
}

void NetworkManager::SendMessage(const Message& message) {
    for (auto& client : clients_) {
        boost::asio::write(*client, boost::asio::buffer(&message.header, sizeof(MessageHeader)));
        boost::asio::write(*client, boost::asio::buffer(message.body));
    }
}

void NetworkManager::ProcessMessages() {
    // 这里可以处理消息队列
}

void NetworkManager::SetOnMessageReceived(std::function<void(const Message&)> callback) {
    onMessageReceived_ = callback;
}

void NetworkManager::AcceptClient() {
    acceptor_->async_accept(
        [this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec) {
                std::cout << "Client connected: " << socket.remote_endpoint().address().to_string() << std::endl;
                clients_.push_back(std::make_unique<tcp::socket>(std::move(socket)));
                ReadMessage(*clients_.back());
            }
            AcceptClient();
        }
    );
}

void NetworkManager::ReadMessage(tcp::socket& socket) {
    auto message = std::make_shared<Message>();
    
    boost::asio::async_read(
        socket,
        boost::asio::buffer(&message->header, sizeof(MessageHeader)),
        [this, &socket, message](boost::system::error_code ec, std::size_t /*length*/) {
            if (!ec) {
                message->body.resize(message->header.size);
                boost::asio::async_read(
                    socket,
                    boost::asio::buffer(message->body),
                    [this, &socket, message](boost::system::error_code ec, std::size_t /*length*/) {
                        if (!ec) {
                            HandleMessage(socket, *message);
                        }
                    }
                );
            }
        }
    );
}

void NetworkManager::HandleMessage(tcp::socket& socket, const Message& message) {
    if (onMessageReceived_) {
        onMessageReceived_(message);
    }
    ReadMessage(socket);
}