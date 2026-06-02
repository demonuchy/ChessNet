#include <boost/asio.hpp>
#include "server.h"


void ConnectionManager::addConnection(std::shared_ptr<Connection> connection) {
    std::lock_guard<std::mutex> lock(mutex);
    connections[connection->uuid] = connection;
    std::cout << "Доавлено соединение :" << connection->uuid << std::endl;
}

void ConnectionManager::removeConnection(const std::string& uuid) {
    std::lock_guard<std::mutex> lock(mutex);
    connections.erase(uuid);
    std::cout << "Удалено соединение :" << uuid << std::endl;
}

std::shared_ptr<Connection> ConnectionManager::getConnection(const std::string& uuid) const {
    std::lock_guard<std::mutex> lock(mutex);
    auto it = connections.find(uuid);
    if (it != connections.end()) {
        return it->second;
    }
    return nullptr;
}

void ConnectionManager::broadcast(const std::string& message){
    std::lock_guard<std::mutex> lock(mutex);
    boost::system::error_code ec;
    for (const auto& [uuid, conn] : connections) {
        std::cout << "Отправленно сообщение :" << message << " кому : " << uuid << std::endl;
        boost::asio::write(conn->socket, boost::asio::buffer(message), ec);
    }   
}

std::pair<std::shared_ptr<Connection>, std::shared_ptr<Connection>> ConnectionManager::findPartner() {
    std::lock_guard<std::mutex> lock(mutex);

    // если нет игроков в очереди выходим 
    if (waitingQueue.empty()) {
        return {nullptr, nullptr};
    }

    // Проверяем мертвые подключения если в очереди есть потключение которого нет в connections удаляем его
    // и до тех пор пока не найдем живое подключение 
    while (!waitingQueue.empty() && !connections.count(waitingQueue.front()->uuid)) {
        std::cout << "Мертвое подключение :" << waitingQueue.front()->uuid << std::endl;
        waitingQueue.pop();
    }
    // если очередь пуста а точнее все подключения в очереди были мертвые выходим 
    if (waitingQueue.empty()) {
        return {nullptr, nullptr};
    }
    // нашли игрока отличноь
    auto p1 = waitingQueue.front(); waitingQueue.pop();

    // Ищем второго игрока также проходя по мертвым подключениям
    while (!waitingQueue.empty() && !connections.count(waitingQueue.front()->uuid)) {
        std::cout << "Мертвое подключение :" << waitingQueue.front()->uuid << std::endl;
        waitingQueue.pop();
    }

    // если все подключения были мертвые добавляем в очередь первого игрока и выходим
    if (waitingQueue.empty()) {
        waitingQueue.push(p1);
        return {nullptr, nullptr};
    }
    std::cout << "Нашли пару игра начинаеться !" << std::endl;
    auto p2 = waitingQueue.front(); waitingQueue.pop();
    std::string gameId = generateGameId();
    p1->gameId = gameId; p1->inGame = true; p1->inQueue = false;
    p2->gameId = gameId; p2->inGame = true; p2->inQueue = false;
    return {p1, p2};
}

void ConnectionManager::addWaitingQueue(std::shared_ptr<Connection> conn){
    std::lock_guard<std::mutex> lock(mutex);
    conn->inQueue = true;
    std::cout << "Игрок " << conn->uuid << " добавлен в очередь" << std::endl;
    waitingQueue.push(conn);
}