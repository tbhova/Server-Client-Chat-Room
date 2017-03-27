#ifndef CLIENTSOCKETMANAGER_H
#define CLIENTSOCKETMANAGER_H

#include <netinet/in.h>

class ClientSocketManager {
public:
    ClientSocketManager();

    int getSocketFd() const { return clientSocketFd; }

private:
    int clientSocketFd = 0;
    struct sockaddr_in serverAddress;
};

#endif // CLIENTSOCKETMANAGER_H
