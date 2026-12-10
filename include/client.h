#ifndef CLIENT_H
#define CLIENT_H

#include <string>

class Client {
private:
    int clientSocket;
    std::string serverIP;
    int port;

public:
    Client(const std::string& ip, int port);
    ~Client();

    bool connectToServer();
    void sendMessages();
    void disconnect();
};

#endif