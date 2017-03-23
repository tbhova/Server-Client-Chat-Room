#ifndef SERVERSOCKETMANAGER_H
#define SERVERSOCKETMANAGER_H

#include <QObject>
#include <QVector>
#include <netinet/in.h>

#include "serversocket.h"

class ServerSocketManager : public QObject {
    Q_OBJECT
public:
    explicit ServerSocketManager(QObject *parent = 0);

signals:

public slots:

private:
    QVector<ServerSocket*> sockets;
    struct sockaddr_in serverAddress;
};

#endif // SERVERSOCKETMANAGER_H
