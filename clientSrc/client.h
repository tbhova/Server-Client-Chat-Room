#ifndef CLIENT_H
#define CLIENT_H

#include "clientsocketmanager.h"

class Client {
public:
    Client();
    virtual ~Client();

    void run();

private:
    ClientSocketManager* clientSocket;

    void parseInput(std::string input);
};

#endif // CLIENT_H
