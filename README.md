# TCP Client-Server Communication Application

A C++17 TCP client-server application demonstrating socket programming,
multithreading, message exchange, and server-side event logging.

## Features

- TCP socket communication
- Client-server connection
- Multiple client handling using threads
- Message sending and receiving
- Server event logging with timestamps
- Basic connection and error handling

## Technologies

- C++17
- TCP/IP
- Linux POSIX Sockets
- Multithreading
- STL
- Git and GitHub

## Build

```bash
mkdir -p data

g++ -std=c++17 -Wall -Wextra -pedantic -pthread \
src/server.cpp src/Logger.cpp -o server

g++ -std=c++17 -Wall -Wextra -pedantic \
src/client.cpp -o client
```

## Run

Open two terminals.

Terminal 1:

```bash
./server
```

Terminal 2:

```bash
./client
```

Enter messages in the client terminal. The server will return an
acknowledgement.

Type `exit` to disconnect the client.