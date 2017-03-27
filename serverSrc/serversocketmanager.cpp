#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>

#include "serversocketmanager.h"

//ServerSocketManager::ServerSocketManager(QObject *parent) : QObject(parent) {
//    // Step 1. create master socket
//    socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
//    if (socketFileDescriptor == -1) {
//        perror("socket");
//        exit(1);
//    }


//    // Step 2. initialize the serverAddress struct
//    memset(&serverAddress, '0', sizeof(serverAddress));

//    //TCP IPV4 socket
//    serverAddress.sin_family = AF_INET;

//    //Any incoming IP address for the server
//    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

//    serverAddress.sin_port = htons(6513);


//    // Step 3. bind socket and socket data struct
//    if (bind(socketFileDescriptor, (sockaddr*)(&serverAddress), sizeof(serverAddress)) < 0 ) {
//        perror("bind");
//        exit(1);
//    }


//    // Step 4. establish and set wait queue to 10 pending connections
//    listen(socketFileDescriptor, 10);


//    fds = new fd_set();
//}

//ServerSocketManager::~ServerSocketManager() {
//    foreach (ServerSocket* socket, sockets) {
//        delete socket;
//    }
//}

//void ServerSocketManager::addSocket() {
//    sockets.push_back(new ServerSocket(&serverAddress));
//    FD_SET(sockets.last()->getSocketFd(), fds);
//}

//int ServerSocketManager::getMaxFd() {
//    int maxFd = 0;
//    foreach (ServerSocket* socket, sockets) {
//        if (socket->getSocketFd() > maxFd) {
//            maxFd = socket->getSocketFd();
//        }
//    }
//    return maxFd;
//}

int ServerSocketManager::getMaxFd() {
    int maxFd = 0;
    foreach (int socket, clientSockets) {
        if (socket > maxFd) {
            maxFd = socket;
        }
    }
    return maxFd;
}
