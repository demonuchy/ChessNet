#include <boost/asio.hpp>
#include <iostream>
#include <thread>
#include "server.h"

using boost::asio::ip::tcp;


std::atomic<bool> serverRunning{true};



void game(std::shared_ptr<Connection> p1,std::shared_ptr<Connection> p2){
    char data[1024];
    boost::system::error_code ec;
    while (serverRunning){
        // Ждём ход от p2
        size_t len = p1->socket.read_some(boost::asio::buffer(data), ec);
        if (ec) break;
        boost::asio::write(p2->socket, boost::asio::buffer(data, len), ec);
        if (ec) break;
        
        // Ждём ход от p2
        len = p2->socket.read_some(boost::asio::buffer(data), ec);
        if (ec) break;
        boost::asio::write(p1->socket, boost::asio::buffer(data, len), ec);
        if (ec) break;
    }
    std::cout << "Game over " << p1->uuid << " and " << p2->uuid << std::endl;
}

void matchMakerLoop(ConnectionManager& connManager){
    std::cout << "Match make ..." << std::endl;
    while(true){
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        //std::cout << "Search ..." << std::endl;
        auto [p1, p2] = connManager.findPartner();
        if(p1 && p2){
            std::cout << "Match found! Starting game..." << std::endl;
            boost::asio::write(p1->socket, boost::asio::buffer("START WHITE\n"));
            boost::asio::write(p2->socket, boost::asio::buffer("START BLACK\n"));
            std::thread([p1, p2]() {
                game(p1, p2);
            }).detach();
        }
    }
}

void handleClient(tcp::socket socket, ConnectionManager& connManager) {
    std::cout << "Client connected!" << std::endl;
    std::shared_ptr<Connection> conn = std::make_shared<Connection>(std::move(socket));
    connManager.addConnection(conn);

    char data[1024];
    boost::system::error_code error;
    while (true) {
        size_t len = conn->socket.read_some(boost::asio::buffer(data), error);
        if (error) {
            std::cout << "Client disconnected" << std::endl;
            connManager.removeConnection(conn->uuid);
            break;
        }
        std::string message(data, len);
        std::cout << "Received: '" << message << "' (length: " << message.length() << ")" << std::endl;
        message.erase(std::remove_if(message.begin(), message.end(), ::isspace), message.end());
        std::cout << "Cleaned message: '" << message << "'" << std::endl;

        if (message == "Newgame") {
            if(conn->inQueue || conn->inGame){
                std::cout << "Игрок " << conn->uuid << " Уже в игре или ожидает" << std::endl;
                boost::asio::write(conn->socket, boost::asio::buffer("You are already in queue!\n"));
                continue;
            }
            std::cout << "Player " << conn->uuid << " wants to play" << std::endl;
            connManager.addWaitingQueue(conn);
            boost::asio::write(conn->socket, boost::asio::buffer("Searching for opponent...\n"));
        }
    }
}

int main() {
    try {
        ConnectionManager connManager;
        boost::asio::io_context io_context;
        tcp::acceptor acceptor(io_context, tcp::endpoint(tcp::v4(), 3333));
        std::cout << "Echo server started on port 3333" << std::endl;
        std::cout << "Run match maker ..." << std::endl;
        std::thread matchmaker(matchMakerLoop, std::ref(connManager));
        std::cout<< "Match maker runn succsessful" << std::endl;

        while (true) {
            tcp::socket socket(io_context);
            acceptor.accept(socket);
            std::thread(handleClient, std::move(socket), std::ref(connManager)).detach();
        }  

        matchmaker.join();

    } catch (std::exception& e) {
        serverRunning = false; 
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        std::cerr << "Error: " << e.what() << std::endl;
    }
    return 0;
}