#ifndef SERVER_H
#define SERVER_H

#include <memory>
#include <string>

#include "Logger.h"

class Server {
private:
    int serverSocket;
    int port;
    std::shared_ptr<Logger> logger;

    void handleClient(int clientSocket, int clientNumber);

public:
    explicit Server(int port);
    ~Server();

    bool start();
    void stop();
};

#endif