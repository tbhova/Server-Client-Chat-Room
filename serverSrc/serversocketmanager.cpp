#include <netinet/in.h>

#include "serversocketmanager.h"

ServerSocketManager::ServerSocketManager(QObject *parent) : QObject(parent) {
    //initialize the serverAddress struct
    memset(&serverAddress, '0', sizeof(serverAddress));

    //TCP IPV4 socket
    serverAddress.sin_family = AF_INET;

    //Any incoming IP address for the server
    serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

    serverAddress.sin_port = htons(6513);

    fds = new fd_set();
}

ServerSocketManager::~ServerSocketManager() {
    foreach (ServerSocket* socket, sockets) {
        delete socket;
    }
}

void ServerSocketManager::addSocket() {
    sockets.push_back(new ServerSocket(&serverAddress));
    FD_SET(sockets.last()->getSocketFd(), fds);
}

int ServerSocketManager::getMaxFd() {
    int maxFd = 0;
    foreach (ServerSocket* socket, sockets) {
        if (socket->getSocketFd() > maxFd) {
            maxFd = socket->getSocketFd();
        }
    }
    return maxFd;
}
