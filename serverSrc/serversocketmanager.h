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
    ~ServerSocketManager();

    fd_set* getFds() { return fds; }
    int getMaxFd();

signals:

public slots:

private:
    void monitorSockets();
    void addSocket();

    QVector<ServerSocket*> sockets;
    struct sockaddr_in serverAddress;
    fd_set* fds;
};

#endif // SERVERSOCKETMANAGER_H
