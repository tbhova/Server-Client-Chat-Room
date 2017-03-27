#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QMap>

#include "messageparser.h"
#include "serversocket.h"
#include "socketmanager.h"

class Server : public QObject {
    Q_OBJECT

public:
    Server();
    virtual ~Server();
    void run();

private slots:
    void incomingMessage(const QString message);

    void nameChanged(const QString name);
    void listClients();
    void sendMessage(const QString client, const QString message);
    void shutDownAll(const QString password);
    void broadcastMessage(const QString message);
    void invalidOption(const QString option);

private:
    MessageParser* parser;
    QMap<QString, ServerSocket*> *clients;
    const QString shutDownPassword = "topSecret";
    SocketManager* manager;
};

#endif // SERVER_H
