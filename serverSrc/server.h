#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <QObject>
#include <QList>

#include "messageparser.h"
#include "serversocketmanager.h"
#include "clientsocket.h"

class Server : public QObject {
    Q_OBJECT

public:
    Server();
    virtual ~Server();
    void run();

private slots:
    void nameChanged(const std::string name);
    void listClients();
    void sendMessage(const std::string client, const std::string message);
    void shutDownAll(const std::string password);
    void broadcastMessage(const std::string message);
    void invalidOption(const std::string option);

private:
    MessageParser* parser;
    QList<ClientSocket> clients = QList<ClientSocket>();
    const std::string shutDownPassword = "topSecret";
    ServerSocketManager* manager;
    fd_set fds;

    int getMaxFd();
    void removeFromClients(const int socket);
};

#endif // SERVER_H
