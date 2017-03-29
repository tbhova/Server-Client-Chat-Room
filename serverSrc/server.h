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
    void nameChanged(const std::string &name, const int client);
    void listClients(const int client);
    void sendMessage(const std::string &recipient, const std::string &message, const int client);
    void shutDownAll(const std::string &password, const int client);
    void broadcastMessage(const std::string &message, const int client);
    void invalidOption(const std::string &option, const int client);

private:
    MessageParser* parser;
    QList<ClientSocket> clients = QList<ClientSocket>();
    const std::string shutDownPassword = "topSecret";
    ServerSocketManager* manager;
    fd_set fds;

    int getMaxFd();
    void writeToClient(const std::string &message, const int client);
    void writeToClient(const std::string &message, const ClientSocket &client);
    void writeToAll(const std::string &message);
    void removeFromClients(const int socket);
    std::string findClientBySocket(const int socket) const;
    int findClientByName(const std::string &name) const;
};

#endif // SERVER_H
