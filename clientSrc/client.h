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
};

#endif // CLIENT_H
