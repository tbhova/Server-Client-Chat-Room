#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <QObject>
#include <QMap>

#include "messageparser.h"
#include "serversocketmanager.h"

class Server : public QObject {
    Q_OBJECT

public:
    Server();
    virtual ~Server();
    void run();

private slots:
    void nameChanged(const QString name);
    void listClients();
    void sendMessage(const QString client, const QString message);
    void shutDownAll(const QString password);
    void broadcastMessage(const QString message);
    void invalidOption(const QString option);

private:
    MessageParser* parser;
    QMap<std::string, int> clients = QMap<std::string, int>();
    const std::string shutDownPassword = "topSecret";
    ServerSocketManager* manager;
    fd_set fds;

    int getMaxFd();
    void removeFromClients(const int socket);
};

#endif // SERVER_H
