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

    void parseClientInput(const std::string &input);
    void parseServerOutput(const std::string &output);
};

#endif // CLIENT_H
