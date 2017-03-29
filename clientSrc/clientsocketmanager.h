#ifndef CLIENTSOCKETMANAGER_H
#define CLIENTSOCKETMANAGER_H

#include <netinet/in.h>
#include <string>

class ClientSocketManager {
public:
    ClientSocketManager();

    int getSocketFd() const { return clientSocketFd; }

    std::string readData();
    void writeData(const std::string &data);

private:
    int clientSocketFd = 0;
    struct sockaddr_in serverAddress;
};

#endif // CLIENTSOCKETMANAGER_H
