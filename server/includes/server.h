#include <queue>  
#include <boost/asio.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <mutex>

using boost::asio::ip::tcp;

struct Connection {
    std::string uuid;
    tcp::socket socket;
    bool inGame;
    bool inQueue;
    std::string gameId;

    Connection(tcp::socket socket) : socket(std::move(socket)), inGame(false), inQueue{false} {
        uuid = boost::uuids::to_string(boost::uuids::random_generator()());
    }
};

class ConnectionManager {
public:
    ConnectionManager() = default;
    ~ConnectionManager() = default;
    
    void addConnection(std::shared_ptr<Connection> connection);
    void removeConnection(const std::string& uuid);
    void broadcast(const std::string& message);
    std::string generateGameId() const { 
        return boost::uuids::to_string(boost::uuids::random_generator()()); 
    }
    std::shared_ptr<Connection> getConnection(const std::string& uuid) const;
    
    std::pair<std::shared_ptr<Connection>, std::shared_ptr<Connection>> findPartner();
    void addWaitingQueue(std::shared_ptr<Connection> conn);

private:
    std::unordered_map<std::string, std::shared_ptr<Connection>> connections;
    std::queue<std::shared_ptr<Connection>> waitingQueue;
    mutable std::mutex mutex;
};
