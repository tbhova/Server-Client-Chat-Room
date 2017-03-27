#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h>

#include "serversocketmanager.h"

ServerSocketManager::ServerSocketManager(/*QObject *parent = 0*/) {
    // Step 1. create master socket
    socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFileDescriptor == -1) {
        perror("socket");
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


    fds = new fd_set();
}

ServerSocketManager::~ServerSocketManager() {
//        foreach (ServerSocket* socket, clientSockets) {
//            delete socket;
//        }
        delete fds;
}

int ServerSocketManager::getMaxFd() const {
    int maxFd = 0;
    foreach (int socket, clientSockets) {
        if (socket > maxFd) {
            maxFd = socket;
        }
    }
    return maxFd;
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

QString ServerSocketManager::readFromSocket(const int socketFd) const {
    QString data = "";
    char buf[512];

    int bytes;
    while ((bytes = read(socketFd, &buf, sizeof(buf))) != 0) {
        QString dataRead = QString::fromLocal8Bit(buf, bytes);
        data.append(dataRead);
    }

    return data;
}

void ServerSocketManager::writeToSocket(const QString data, const int socketFd) const {
    int size = data.size();
    char buf[512];

    for (int bytesWritten = 0; bytesWritten < size; bytesWritten += sizeof(buf)) {
        const int bytesToWrite = sizeof(buf) < size ? sizeof(buf) : size;
        write(socketFd, buf, bytesToWrite);
    }
}
