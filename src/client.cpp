#include <iostream>
#include <string>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>

using SocketHandle = SOCKET;
constexpr SocketHandle INVALID_SOCKET_HANDLE = INVALID_SOCKET;

inline void closeSocket(SocketHandle socket) {
    closesocket(socket);
}

inline void cleanupNetwork() {
    WSACleanup();
}

inline int sendFlags() {
    return 0;
}
#else
#include <cerrno>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using SocketHandle = int;
constexpr SocketHandle INVALID_SOCKET_HANDLE = -1;

inline void closeSocket(SocketHandle socket) {
    close(socket);
}

inline void cleanupNetwork() {
}

inline int sendFlags() {
    return MSG_NOSIGNAL;
}
#endif

constexpr int PORT = 8080;
constexpr int BUFFER_SIZE = 1024;

int main() {
#ifdef _WIN32
    WSADATA wsaData{};
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Winsock initialization failed.\n";
        return 1;
    }
#endif

    SocketHandle clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == INVALID_SOCKET_HANDLE) {
        std::cerr << "Socket creation failed.\n";
        cleanupNetwork();
        return 1;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &serverAddress.sin_addr) <= 0) {

        std::cerr << "Invalid server address.\n";
        closeSocket(clientSocket);
        cleanupNetwork();
        return 1;
    }

    if (connect(clientSocket,
                reinterpret_cast<sockaddr*>(&serverAddress),
                sizeof(serverAddress)) < 0) {
#ifdef _WIN32
        std::cerr << "Connection to server failed (error "
                  << WSAGetLastError() << ").\n";
#else
        std::cerr << "Connection to server failed: "
                  << std::strerror(errno) << '\n';
#endif

        closeSocket(clientSocket);
        cleanupNetwork();
        return 1;
    }

    std::cout << "Connected to TCP server!\n";
    std::cout << "Type 'exit' to disconnect.\n";

    std::string message;

    while (true) {

        std::cout << "\nEnter message: ";

        if (!std::getline(std::cin, message)) {
            break;
        }

        if (message == "exit") {
            break;
        }

        message += '\n';

        size_t totalSent = 0;

        while (totalSent < message.size()) {
            const int bytesSent = send(
                clientSocket,
                message.data() + totalSent,
                static_cast<int>(message.size() - totalSent),
                sendFlags()
            );

            if (bytesSent <= 0) {
                std::cerr << "Sending failed.\n";
                closeSocket(clientSocket);
                cleanupNetwork();
                return 1;
            }

            totalSent += static_cast<size_t>(bytesSent);
        }

        std::string response;
        char buffer[BUFFER_SIZE];
        bool receivedLine = false;

        while (!receivedLine) {
            const int bytesReceived =
                recv(clientSocket, buffer, sizeof(buffer), 0);

            if (bytesReceived <= 0) {
                std::cerr << "Server disconnected.\n";
                closeSocket(clientSocket);
                cleanupNetwork();
                return 1;
            }

            response.append(buffer,
                            static_cast<size_t>(bytesReceived));

            if (response.find('\n') != std::string::npos) {
                receivedLine = true;
            }
        }

        std::cout << "Server response: " << response;
    }

    closeSocket(clientSocket);
    cleanupNetwork();

    std::cout << "\nDisconnected from server.\n";

    return 0;
}