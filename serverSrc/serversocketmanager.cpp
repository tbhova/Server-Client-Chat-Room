#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h>
#include <iostream>

#include "serversocketmanager.h"
#include "socketmanager.hpp"

using namespace std;

ServerSocketManager::ServerSocketManager(/*QObject *parent = 0*/) {
    // Step 1. create master socket
    socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFileDescriptor == -1) {
        perror("socket");
        exit(1);
    }

    // Step 1.5 Set the socket to accept multiple connections
    int socketOption = 1;
    if (setsockopt(socketFileDescriptor, SOL_SOCKET, SO_REUSEADDR, (char*)&socketOption, sizeof(socketOption)) < 0) {
        perror("setsockopt");
        exit(1);
    }


    // Step 2. initialize the serverAddress struct
    memset(&serverAddress, '0', sizeof(serverAddress));

    //TCP IPV4 socket
    serverAddress.sin_family = AF_INET;

    //Any incoming IP address for the server
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    serverAddress.sin_port = htons(6513);


    // Step 3. bind socket and socket data struct
    if (bind(socketFileDescriptor, (sockaddr*)(&serverAddress), sizeof(serverAddress)) < 0 ) {
        perror("bind");
        exit(1);
    }


    // Step 4. establish and set wait queue to 10 pending connections
    listen(socketFileDescriptor, 10);
}

ServerSocketManager::~ServerSocketManager() {

}

int ServerSocketManager::addSocket() {
    int addressLength = sizeof(serverAddress);
    int socketFd = accept(socketFileDescriptor, (sockaddr*)(&serverAddress), (socklen_t*)(&addressLength));
    if (socketFd < 0) {
        perror("accept");
        exit(1);
    }

    return socketFd;
}

string ServerSocketManager::readFromSocket(const int socketFd) const {
    return SocketManager::readData(socketFd);
}

bool ServerSocketManager::writeToSocket(const string data, const int socketFd) const {
    return SocketManager::writeData(data, socketFd);
}

bool ServerSocketManager::writeToSocket(const QString data, const int socketFd) const {
    return SocketManager::writeData(data.toStdString(), socketFd);
}
