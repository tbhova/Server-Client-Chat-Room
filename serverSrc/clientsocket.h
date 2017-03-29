#ifndef CLIENTSOCKET_H
#define CLIENTSOCKET_H

#include <string>

struct ClientSocket {
    std::string name;
    int socketFd;

    ClientSocket(const std::string &name, const int socketFd) : name(name), socketFd(socketFd) {}
};

#endif // CLIENTSOCKET_H
