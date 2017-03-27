#ifndef SERVERSOCKETMANAGER_H
#define SERVERSOCKETMANAGER_H

#include <QObject>
#include <QVector>
#include <netinet/in.h>

//#include "serversocket.h"

class ServerSocketManager /*: public QObject*/ {
public:
    explicit ServerSocketManager(/*QObject *parent = 0*/);

    virtual ~ServerSocketManager();

    fd_set* getFds() { return fds; }
    int getMaxFd() const;
    int addSocket();
    int getMasterSocket() const { return socketFileDescriptor; }
    QString readFromSocket(const int socketFd) const;
    void writeToSocket(const QString data, const int socketFd) const;

private:
    void monitorSockets();

    QVector<int> clientSockets;
    struct sockaddr_in serverAddress;
    fd_set* fds;
    int socketFileDescriptor = 0;
};

#endif // SERVERSOCKETMANAGER_H
