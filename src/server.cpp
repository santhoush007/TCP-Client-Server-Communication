#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <memory>
#include <atomic>
#include <csignal>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

#include "../include/Logger.h"

constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

std::atomic<int> activeClients{0};

void handleClient(int clientSocket, int clientNumber,
                  std::shared_ptr<Logger> logger) {

    ++activeClients;

    logger->log("Client " + std::to_string(clientNumber) +
                " connected.");

    char buffer[BUFFER_SIZE];

    while (true) {
        std::memset(buffer, 0, sizeof(buffer));

        ssize_t bytesReceived =
            recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytesReceived <= 0) {
            break;
        }

        std::string message(buffer, bytesReceived);

        logger->log("Client " + std::to_string(clientNumber) +
                    " sent: " + message);

        std::string response = "Server received: " + message;

        std::string framedResponse = response + "\n";

        size_t totalSent = 0;

        while (totalSent < framedResponse.size()) {
            ssize_t bytesSent = send(
                clientSocket,
                framedResponse.data() + totalSent,
                framedResponse.size() - totalSent,
#ifdef _WIN32
                0
#else
                MSG_NOSIGNAL
#endif
            );

            if (bytesSent <= 0) {
                break;
            }

            totalSent += static_cast<size_t>(bytesSent);
        }

        if (totalSent < framedResponse.size()) {
            break;
        }
    }

    close(clientSocket);

    --activeClients;

    logger->log("Client " + std::to_string(clientNumber) +
                " disconnected.");
}

int main() {

    auto logger = std::make_shared<Logger>("data/server.log");

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0) {
        std::cerr << "Socket creation failed.\n";
        return 1;
    }

    int reuseAddress = 1;

    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&reuseAddress),
               sizeof(reuseAddress));

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(PORT);

    if (bind(serverSocket,
             reinterpret_cast<sockaddr*>(&serverAddress),
             sizeof(serverAddress)) < 0) {

        std::cerr << "Binding failed. Port may already be in use.\n";
        close(serverSocket);
        return 1;
    }

    if (listen(serverSocket, 10) < 0) {
        std::cerr << "Listening failed.\n";
        close(serverSocket);
        return 1;
    }

    logger->log("TCP Server started on port " +
                std::to_string(PORT));

    std::vector<std::thread> clientThreads;
    int clientNumber = 0;

    while (true) {

        sockaddr_in clientAddress{};
        socklen_t clientLength = sizeof(clientAddress);

        int clientSocket = accept(
            serverSocket,
            reinterpret_cast<sockaddr*>(&clientAddress),
            &clientLength
        );

        if (clientSocket < 0) {
            std::cerr << "Client connection failed.\n";
            continue;
        }

        ++clientNumber;

        clientThreads.emplace_back(
            handleClient,
            clientSocket,
            clientNumber,
            logger
        );

        logger->log("Active clients: " +
                    std::to_string(activeClients.load()));
    }

    for (auto& clientThread : clientThreads) {
        if (clientThread.joinable()) {
            clientThread.join();
        }
    }

    close(serverSocket);

    return 0;
}
