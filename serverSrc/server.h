#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <QObject>
#include <QList>

#include "serversocketmanager.h"

class Server : public QObject {
    Q_OBJECT

public:
    Server();
    virtual ~Server();
    void run();

private:
    QList<int> clients = QList<int>();
    const std::string shutDownPassword = "topSecret";
    ServerSocketManager* manager;
    fd_set fds;

    int getMaxFd();
    void writeToClient(const std::string &message, const int client);
    void writeToAll(const std::string &message);
    void removeFromClients(const int socket);
    std::string findClientBySocket(const int socket) const;
    int findClientByName(const std::string &name) const;
    std::string parseMessage(const std::string &message);
};

#endif // SERVER_H
